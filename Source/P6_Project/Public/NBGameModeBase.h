#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NBGameModeBase.generated.h"

class ANBPlayerController;
/**
1. **GameModeBase의 판정 로직 구현**
	- [x]  기본적인 멀티플레이 채팅 구현
	- [x]  정답 숫자 3자리를 생성하는 함수 구현
		- 게임 시작 시 서버에서 1~9 사이의 중복되지 않는 3자리 숫자 생성
		- 예: 386, 594
	- [x]  깐깐한 입력 검사 : 사용자가 입력한 숫자이 규칙에 맞는지 검사합니다.
		- 3자리 숫자인가?
		- 문자가 포함되지는 않았는가?
		- 중복되는 숫자가 있는가?
		- 위 조건에 맞지 않으면 "다시 입력하세요"라는 안내를 출력하고 기회를 소진하지 않습니다.
	- [x]  판정 로직 구현: 제시된 숫자와 정답을 비교하여 결과를 계산합니다.
		- **S(Strike):** 숫자와 자리가 모두 일치
		- **B(Ball):** 숫자는 존재하지만 자리가 불일치
		- **OUT:** 일치하는 숫자가 하나도 없음
		- 결과값은 "1S1B", "OUT" 등의 문자열로 반환합니다.

---

2. **PlayerState 클래스를 활용한 시도 횟수 관리**
	- [X]  기회 제한 시스템
		- 각 플레이어에게 기본 3회의 기회를 부여합니다.
	- [x]  시도 횟수 업데이트
		- 각 플레이어들의 현재 시도 횟수를 관리합니다.
		- 채팅(숫자 입력)을 입력할 때마다 현재 시도 횟수를 1씩 증가시킵니다.
		- [x]  플레이어가 숫자를 입력할 때마다 현재 시도 횟수와 최대 시도 횟수가 보이게 구현합니다.
			- Getter 함수 구현
			- 예 ) `[현재 시도 횟수 / 최대 시도 횟수]`

---

3. **게임 제어 : 승리, 무승부 그리고 리셋**
	- [X]  게임 결과(승리, 무승부)를 알리기 위한 공지 위젯 생성.
	- [X]  적절한 클래스에서 현재 게임 결과를 판단하는 멤버 함수 구현.
		- [X]  승리 판정
			- 누구든 3번의 기회 안에 3S를 먼저 달성하면 즉시 해당 플레이어를 Winner로 판정합니다.
			- 승리한 플레이어가 누구인지 공지 위젯을 알립니다.
		- [X]  무승부 판정
			- 모든 플레이어가 3번의 기회를 모두 소모했음에도 3S를 맞추지 못했다면 무승부로 판정합니다.
			- 무승부 사실을 공지 위젯으로 알립니다.
	- [x]  게임 리셋 시스템
		- [X]  게임 결과 공지 위젯을 띄운 후(Winner가 나오거나 무승부),
		모든 데이터를 초기화하고 정답 숫자를 새로 생성하여 게임을 재시작합니다.

4. **턴 제어 기능**
	- [X]  **실시간 타이머 위젯:** 화면에 남은 시간이 줄어드는 UI를 띄웁니다.
	- [X]  **시간 동기화**
		- 서버에서 남은 시간을 관리합니다.
		- 위젯에 그 값을 바인딩하여 모든 플레이어가 동일한 시간을 보게 합니다.
	- [X]  **입력 차단**
		- 남은 시간이 0초가 되면 숫자 야구 플레이를 할 수 없습니다.
		- 입력창을 막거나, 숫자를 입력해도 서버에서 받아주지 않도록 구현해보세요.

---

5. **턴 내에 숫자 야구(채팅을 입력)하지 않을 시 기회 소진 기능**
	- [X]  **활동 체크:** 해당 턴에 숫자를 입력했는지 여부를 판별하는 체크 변수를 활용합니다.
	- [X]  **턴 전환 시스템 :** 플레이어가 숫자를 입력하거나 시간이 종료될 경우
		- [X]  다음 플레이어에게 플레이 권한을 넘깁니다.
		- [X]  시도 횟수를 1회 차감합니다.
 */
UCLASS()
class P6_PROJECT_API ANBGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	void SendClientMessageString(const ANBPlayerController* PlayerController, const FString& InMessageString);
	void StartGame(const float InMaxRemainingTime, const int32 MaxGuessCount);

protected:
	virtual void OnPostLogin(AController* NewPlayer) override;
	virtual void BeginPlay() override;

private:
	int32 PlayerIndex = 0;
	TArray<TObjectPtr<ANBPlayerController>> AllPlayerControllers;

	bool bIsGamePlaying = false;
	float MaxRemainingTime;
	TArray<int32> SecretNumberArray;
	int32 CurrentTurnPlayerIndex;
	const float LoopTurnTime = 0.1f;

	bool IsAnswer = false;
	bool IsCorrectAnswer = false;

	FTimerHandle TurnTimerHandle = FTimerHandle();

	static TArray<int32> GenerateRandomDigitNumber(int32 Digits);
	static FString CalculateNumberString(const TArray<int32>& DigitNumberArray, const FString& InNumberString);

	void OnTurnTimerHandle();
};
