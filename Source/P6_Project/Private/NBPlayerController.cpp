#include "NBPlayerController.h"

#include "MyNoticeWidget.h"
#include "MyUserWidget.h"
#include "NBGameModeBase.h"
#include "NBGameStateBase.h"
#include "GameFramework/GameModeBase.h"
#include "Kismet/GameplayStatics.h"

void ANBPlayerController::Server_PrintChatMessageString_Implementation(const FString& InMessageString)
{
	AGameModeBase* GameModeBase = UGameplayStatics::GetGameMode(this);
	if (!IsValid(GameModeBase))
		return;

	ANBGameModeBase* GameMode = Cast<ANBGameModeBase>(GameModeBase);
	if (!IsValid(GameMode))
		return;

	GameMode->SendClientMessageString(this, InMessageString);
}

void ANBPlayerController::Client_PrintChatMessageString_Implementation(const FString& InMessageString)
{
	if (!MyUserWidget)
		return;

	MyUserWidget->UpdateTotalTxt(FText::FromString(InMessageString));
}

void ANBPlayerController::Server_StartGame_Implementation(const float MaxRemainingTime, const int32 MaxGuessCount)
{
	AGameModeBase* GameModeBase = UGameplayStatics::GetGameMode(this);
	if (!GameModeBase)
		return;

	ANBGameModeBase* GameMode = Cast<ANBGameModeBase>(GameModeBase);
	if (!GameMode)
		return;

	GameMode->StartGame(MaxRemainingTime, MaxGuessCount);
}

void ANBPlayerController::Client_StartGame_Implementation()
{
	if (!MyUserWidget)
		return;

	MyUserWidget->SetGamePlayButton(false);
	MyUserWidget->SetTurnWidget(true);
}

void ANBPlayerController::Client_ChangedTurn_Implementation(const bool IsMyTurn, const float RemainingTime)
{
	if (!MyUserWidget)
		return;

	MyUserWidget->UpdateTurnWidget(IsMyTurn, RemainingTime);
}

void ANBPlayerController::Client_EndGame_Implementation(const EEndGameType EndGameType)
{
	if (!MyUserWidget)
		return;

	MyUserWidget->SetGamePlayButton(true);
	MyUserWidget->SetTurnWidget(false);

	if (MyNoticeWidgetClass)
	{
		MyNoticeWidget = CreateWidget<UMyNoticeWidget>(this, MyNoticeWidgetClass);
		if (!MyNoticeWidget)
			return;
		MyNoticeWidget->AddToViewport();

		switch (EndGameType)
		{
		case Win:
			MyNoticeWidget->UpdateNotice(TEXT("당신은 승리하였습니다."));
			break;
		case Lose:
			MyNoticeWidget->UpdateNotice(TEXT("당신은 패배하였습니다."));
			break;
		case Draw:
			MyNoticeWidget->UpdateNotice(TEXT("무승부입니다."));
			break;
		}
	}
}

void ANBPlayerController::UpdateTimerWidget(const float RemainingTime) const
{
	if (!MyUserWidget)
		return;

	MyUserWidget->UpdateTurnTimer(RemainingTime);
}

void ANBPlayerController::BeginPlay()
{
	Super::BeginPlay();

	SetShowMouseCursor(true);

	const FInputModeUIOnly InputModeUIOnly;
	SetInputMode(InputModeUIOnly);

	if (MyUserWidgetClass)
	{
		MyUserWidget = CreateWidget<UMyUserWidget>(this, MyUserWidgetClass);
		if (MyUserWidget)
			MyUserWidget->AddToViewport();
	}
}
