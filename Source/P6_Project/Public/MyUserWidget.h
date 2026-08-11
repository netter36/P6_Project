#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MyUserWidget.generated.h"

class UScrollBox;
class UImage;
class UButton;
class UTextBlock;
DECLARE_DYNAMIC_DELEGATE_OneParam(FOnTxtInptEnter, const FText&, InputText);

class UEditableTextBox;
/**
 *
 */
UCLASS()
class P6_PROJECT_API UMyUserWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void UpdateTotalTxt(const FText& AddText) const;
	void SetGamePlayButton(const bool bIsEnable) const;
	void SetTurnWidget(const bool bIsEnable) const;
	void UpdateTurnWidget(const bool bIsMyTurn, const float RemainingTime) const;
	void UpdateTurnTimer(const float RemainingTime) const;

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TotalTxtBlock;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UScrollBox> ScrollBox;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UEditableTextBox> EditTxtInput;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> GamePlayButton;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> GamePlayButtonTxt;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UImage> TurnImage;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> TurnTxtBlock;

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void OnTxtInputCommited(const FText& InputText, ETextCommit::Type CommitMethod) const;

	UFUNCTION()
	void OnGamePlayButtonClicked() const;
};
