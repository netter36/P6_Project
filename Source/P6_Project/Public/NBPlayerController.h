#pragma once

#include "CoreMinimal.h"
#include "NBPlayerController.generated.h"

class UMyNoticeWidget;
class UMyUserWidget;

UENUM()
enum EEndGameType
{
	Win,
	Lose,
	Draw
};

UCLASS()
class P6_PROJECT_API ANBPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	UFUNCTION(Server, Reliable)
	void Server_PrintChatMessageString(const FString& InMessageString);

	UFUNCTION(Client, Reliable)
	void Client_PrintChatMessageString(const FString& InMessageString);

	UFUNCTION(Server, Reliable)
	void Server_StartGame(const float MaxRemainingTime, const int32 MaxGuessCount);

	UFUNCTION(Client, Reliable)
	void Client_StartGame();

	UFUNCTION(Client, Reliable)
	void Client_ChangedTurn(const bool IsMyTurn, const float RemainingTime);

	UFUNCTION(Client, Reliable)
	void Client_EndGame(const EEndGameType EndGameType);

	UFUNCTION()
	void UpdateTimerWidget(const float RemainingTime) const;

protected:
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UMyUserWidget> MyUserWidgetClass;

	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UMyNoticeWidget> MyNoticeWidgetClass;

	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<UMyUserWidget> MyUserWidget;

	UPROPERTY()
	TObjectPtr<UMyNoticeWidget> MyNoticeWidget;
};
