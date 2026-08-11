#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MyNoticeWidget.generated.h"

class UTextBlock;
class UButton;

UCLASS()
class P6_PROJECT_API UMyNoticeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void UpdateNotice(const FString& NoticeText) const;

protected:
	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UTextBlock> NoticeTextBlock;

	UPROPERTY(meta=(BindWidget))
	TObjectPtr<UButton> ConfirmButton;

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	UFUNCTION()
	void OnConfirmButtonClicked();
};
