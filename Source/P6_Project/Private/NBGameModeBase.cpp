#include "NBGameModeBase.h"

#include "EngineUtils.h"
#include "NBGameStateBase.h"
#include "NBPlayerController.h"
#include "NBPlayerState.h"

void ANBGameModeBase::SendClientMessageString(const ANBPlayerController* PlayerController,
                                              const FString& InMessageString)
{
	if (!PlayerController)
		return;

	ANBPlayerState* PlayerState = PlayerController->GetPlayerState<ANBPlayerState>();

	if (!PlayerState)
		return;

	FString ChatMessageString;
	FStringFormatNamedArguments NamedArgs;
	NamedArgs.Add(TEXT("PlayerName"), PlayerState->PlayerNameString);

	// 그냥 채팅인지 답을 위해 숫자를 입력한건지 구분하는 부분
	if (InMessageString.Len() == 3 && InMessageString.IsNumeric())
	{
		TSet<TCHAR> CharacterSet;

		for (TCHAR Char : InMessageString)
		{
			CharacterSet.Add(Char);
		}

		if (!bIsGamePlaying)
		{
			ChatMessageString = TEXT("System: 아직 게임이 시작되지 않았습니다.");
		}
		else if (CurrentTurnPlayerIndex != PlayerState->Index) // 본인의 턴인지 확인하는 부분
		{
			ChatMessageString = FString::Format(TEXT("System: {PlayerName} 님의 차례가 아닙니다."), NamedArgs);
		}
		else if (CharacterSet.Num() == InMessageString.Len())
		{
			const FString ResultString = CalculateNumberString(SecretNumberArray, InMessageString);
			IsAnswer = true;
			IsCorrectAnswer = ResultString == TEXT("3S0B");

			PlayerState->CurrentGuessCount++; // 입력 횟수 증가

			const int32 RemainingCount = PlayerState->MaxGuessCount - PlayerState->CurrentGuessCount;

			NamedArgs.Add(TEXT("ResultString"), ResultString);
			NamedArgs.Add(TEXT("RemainingCount"), RemainingCount);

			// System: 결과는 3S0B 이며 현재 3회 남았습니다.(PlayerName)
			ChatMessageString = FString::Format(
				TEXT("System: 결과는 {ResultString} 이며 현재 {RemainingCount} 회 남았습니다.({PlayerName})"), NamedArgs);
		}
		else
		{
			ChatMessageString = FString::Format(TEXT("System: 중복된 숫자가 있습니다. 다시 입력해주세요. ({PlayerName})"), NamedArgs);
		}
	}
	else
	{
		NamedArgs.Add(TEXT("InMessageString"), InMessageString);
		ChatMessageString = FString::Format(TEXT("{PlayerName}: {InMessageString}"), NamedArgs);
	}

	// 모든 클라이언트에 메시지 전송
	for (TActorIterator<ANBPlayerController> ActorItr(GetWorld()); ActorItr; ++ActorItr)
	{
		if (ANBPlayerController* NBPlayerController = *ActorItr)
		{
			NBPlayerController->Client_PrintChatMessageString(ChatMessageString);
		}
	}
}

void ANBGameModeBase::StartGame(const float InMaxRemainingTime, const int32 MaxGuessCount)
{
	bIsGamePlaying = true;
	MaxRemainingTime = InMaxRemainingTime;

	SecretNumberArray = GenerateRandomDigitNumber(3);
	CurrentTurnPlayerIndex = -1;

	IsAnswer = false;
	IsCorrectAnswer = false;

	FString SecretNumberString;
	for (const int32 Number : SecretNumberArray)
		SecretNumberString += FString::FromInt(Number);

	UE_LOG(LogTemp, Warning, TEXT("랜덤 3자리 번호 생성 결과 : %s"), *SecretNumberString);

	if (ANBGameStateBase* GameStateBase = GetGameState<ANBGameStateBase>())
	{
		GameStateBase->RemainingTime = 0; // 첫번째는 바로 시작하기 위해 남은 시간을 0으로 설정
	}

	for (int32 i = 0; i < AllPlayerControllers.Num(); ++i)
	{
		ANBPlayerController* PlayerController = AllPlayerControllers[i];
		if (!PlayerController)
			continue;

		ANBPlayerState* PlayerState = PlayerController->GetPlayerState<ANBPlayerState>();
		if (!PlayerState)
			continue;

		// 모든 플레이어의 초기값 설정
		PlayerState->CurrentGuessCount = 0;
		PlayerState->MaxGuessCount = MaxGuessCount;
		PlayerState->Index = i; // 플레이어 인덱스

		PlayerController->Client_StartGame();
	}

	// 타이머를 위해 설정하는 부분
	GetWorld()->GetTimerManager().ClearTimer(TurnTimerHandle);
	GetWorld()->GetTimerManager().SetTimer(TurnTimerHandle, this, &ANBGameModeBase::OnTurnTimerHandle, LoopTurnTime,
	                                       true);
}

void ANBGameModeBase::OnPostLogin(AController* NewPlayer)
{
	Super::OnPostLogin(NewPlayer);

	ANBPlayerController* NBPlayerController = Cast<ANBPlayerController>(NewPlayer);
	if (!NBPlayerController)
		return;

	AllPlayerControllers.Add(NBPlayerController);

	ANBPlayerState* PlayerState = NBPlayerController->GetPlayerState<ANBPlayerState>();
	if (!PlayerState)
		return;

	PlayerIndex++;
	PlayerState->PlayerNameString = FString::Printf(TEXT("플레이어%03d"), PlayerIndex);

	if (ANBGameStateBase* GameStateBase = GetGameState<ANBGameStateBase>())
	{
		GameStateBase->Multicast_LoginMessage(PlayerState->PlayerNameString);
	}
}

void ANBGameModeBase::BeginPlay()
{
	Super::BeginPlay();
}

TArray<int32> ANBGameModeBase::GenerateRandomDigitNumber(int32 Digits)
{
	TArray<int32> Result;

	TArray NumberArray = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

	if (Digits <= 0 || Digits > NumberArray.Num())
	{
		return Result;
	}

	for (int32 i = 0; i < Digits; i++)
	{
		const int32 RandomIndex = FMath::RandRange(0, NumberArray.Num() - 1);
		Result.Add(NumberArray[RandomIndex]);
		NumberArray.RemoveAt(RandomIndex);
	}

	return Result;
}

FString ANBGameModeBase::CalculateNumberString(const TArray<int32>& DigitNumberArray, const FString& InNumberString)
{
	if (DigitNumberArray.Num() != 3 || InNumberString.Len() != 3)
		return TEXT("ERROR");

	int32 StrikeCount = 0, BallCount = 0;

	for (int32 i = 0; i < 3; ++i)
	{
		int32 RealInt = InNumberString[i] - TEXT('0');
		if (DigitNumberArray[i] == RealInt)
			StrikeCount++;
		else if (DigitNumberArray.Contains(RealInt))
			BallCount++;
	}

	if (StrikeCount == 0 && BallCount == 0)
		return TEXT("OUT");

	return FString::Printf(TEXT("%dS%dB"), StrikeCount, BallCount);
}

void ANBGameModeBase::OnTurnTimerHandle()
{
	if (AllPlayerControllers.Num() <= 0)
	{
		GetWorld()->GetTimerManager().ClearTimer(TurnTimerHandle);
		return;
	}

	ANBGameStateBase* GameStateBase = GetGameState<ANBGameStateBase>();
	if (!GameStateBase)
		return;

	GameStateBase->RemainingTime = FMath::Max(0.0f, GameStateBase->RemainingTime - LoopTurnTime);

	// 답변을 입력한 경우 남은 시간 무시
	if (!IsAnswer && GameStateBase->RemainingTime > 0)
		return;

	if (CurrentTurnPlayerIndex >= 0 && !IsAnswer) // 첫 턴을 제외 하고 시간이 지나면 카운트 증가하게
	{
		ANBPlayerState* PlayerState = AllPlayerControllers[CurrentTurnPlayerIndex]->GetPlayerState<ANBPlayerState>();
		if (!PlayerState)
			return;

		PlayerState->CurrentGuessCount++; // 카운트 증가
	}

	IsAnswer = false; // 답변 입력 여부 초기화

	// 정답인 경우 승리 / 패배 처리
	if (IsCorrectAnswer)
	{
		GetWorld()->GetTimerManager().ClearTimer(TurnTimerHandle);
		for (int32 i = 0; i < AllPlayerControllers.Num(); ++i)
		{
			const EEndGameType EndGameType = i == CurrentTurnPlayerIndex ? Win : Lose;
			AllPlayerControllers[i]->Client_EndGame(EndGameType); // 마지막에 답변한 플레이어만 승리 처리하고 나머지는 패배 처리
		}
		bIsGamePlaying = false;
		return;
	}

	// 모든 플레이어가 턴이 끝났는지 확인
	bool IsAllOverTurn = true;
	for (const auto Controller : AllPlayerControllers)
	{
		ANBPlayerState* PlayerState = Controller->GetPlayerState<ANBPlayerState>();
		if (!PlayerState)
			continue;

		if (PlayerState->CurrentGuessCount < PlayerState->MaxGuessCount)
		{
			IsAllOverTurn = false;
			break;
		}
	}

	GameStateBase->RemainingTime = MaxRemainingTime; // 남은 시간을 초기화

	// 모든 플레이어의 턴이 끝났을 때 무승부 처리
	if (IsAllOverTurn)
	{
		GetWorld()->GetTimerManager().ClearTimer(TurnTimerHandle);
		for (const auto Controller : AllPlayerControllers)
		{
			if (!Controller)
				continue;

			Controller->Client_EndGame(Draw); // 무승부
		}
		bIsGamePlaying = false;
		return;
	}

	// 다음 플레이어의 턴으로 변경
	CurrentTurnPlayerIndex = (CurrentTurnPlayerIndex + 1) % AllPlayerControllers.Num();

	for (int32 i = 0; i < AllPlayerControllers.Num(); ++i)
	{
		const bool IsTurn = i == CurrentTurnPlayerIndex;
		AllPlayerControllers[i]->Client_ChangedTurn(IsTurn, MaxRemainingTime);
	}
}
