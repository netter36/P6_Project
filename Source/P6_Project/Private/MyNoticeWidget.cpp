#include "MyNoticeWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"

void UMyNoticeWidget::UpdateNotice(const FString& NoticeText) const
{
	NoticeTextBlock->SetText(FText::FromString(NoticeText));
}

void UMyNoticeWidget::NativeConstruct()
{
	Super::NativeConstruct();

	ConfirmButton->OnClicked.AddDynamic(this, &UMyNoticeWidget::OnConfirmButtonClicked);
}

void UMyNoticeWidget::NativeDestruct()
{
	Super::NativeDestruct();

	ConfirmButton->OnClicked.RemoveAll(this);
}

void UMyNoticeWidget::OnConfirmButtonClicked()
{
	RemoveFromParent();
}
