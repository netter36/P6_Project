#include "MyUserWidget.h"

#include "NBPlayerController.h"
#include "NBPlayerState.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Components/Image.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"

void UMyUserWidget::UpdateTotalTxt(const FText& AddText) const
{
	const auto TotalTxt = TotalTxtBlock->GetText();

	TotalTxtBlock->SetText(FText::Format(
		FText::FromString(TEXT("{0}\n{1}")), TotalTxt, AddText));

	ScrollBox->ScrollToEnd();
}

void UMyUserWidget::SetGamePlayButton(const bool bIsEnable) const
{
	GamePlayButton->SetIsEnabled(bIsEnable);
	GamePlayButtonTxt->SetText(FText::FromString(bIsEnable ? TEXT("게임 시작") : TEXT("게임중 입니다.")));
}

void UMyUserWidget::SetTurnWidget(const bool bIsEnable) const
{
	TurnImage->SetColorAndOpacity(bIsEnable ? FLinearColor::Red : FLinearColor::Gray);
	TurnTxtBlock->SetVisibility(bIsEnable ? ESlateVisibility::Visible : ESlateVisibility::Hidden);
	TurnTxtBlock->SetText(FText::FromString(TEXT("남은 시간 : 00.0")));
}

void UMyUserWidget::UpdateTurnWidget(const bool bIsMyTurn, const float RemainingTime) const
{
	APlayerController* OwningPlayerController = GetOwningPlayer();
	if (!OwningPlayerController)
		return;

	ANBPlayerState* OwningPlayerState = OwningPlayerController->GetPlayerState<ANBPlayerState>();
	if (!OwningPlayerState)
		return;

	TurnImage->SetColorAndOpacity(bIsMyTurn ? FLinearColor::Green : FLinearColor::Red);
	TurnTxtBlock->SetText(FText::FromString(FString::Printf(TEXT("남은 시간 : %02.1f"), RemainingTime)));
}

void UMyUserWidget::UpdateTurnTimer(const float RemainingTime) const
{
	TurnTxtBlock->SetText(FText::FromString(FString::Printf(TEXT("남은 시간 : %02.1f"), RemainingTime)));
}

void UMyUserWidget::NativeConstruct()
{
	Super::NativeConstruct();

	EditTxtInput->OnTextCommitted.AddDynamic(this, &UMyUserWidget::OnTxtInputCommited);
	GamePlayButton->OnClicked.AddDynamic(this, &UMyUserWidget::OnGamePlayButtonClicked);
}

void UMyUserWidget::NativeDestruct()
{
	Super::NativeDestruct();

	EditTxtInput->OnTextCommitted.RemoveDynamic(this, &UMyUserWidget::OnTxtInputCommited);
	GamePlayButton->OnClicked.RemoveDynamic(this, &UMyUserWidget::OnGamePlayButtonClicked);
}

void UMyUserWidget::OnTxtInputCommited(const FText& InputText, ETextCommit::Type CommitMethod) const
{
	if (CommitMethod != ETextCommit::OnEnter)
		return;

	APlayerController* OwningPlayerController = GetOwningPlayer();
	if (!OwningPlayerController)
		return;

	ANBPlayerController* NBPlayerController = Cast<ANBPlayerController>(OwningPlayerController);
	if (!NBPlayerController || !OwningPlayerController->IsLocalController())
		return;

	NBPlayerController->Server_PrintChatMessageString(InputText.ToString());

	EditTxtInput->SetText(FText());

	GetWorld()->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateLambda([this]
	{
		EditTxtInput->SetKeyboardFocus();
	}));
}

void UMyUserWidget::OnGamePlayButtonClicked() const
{
	APlayerController* OwningPlayerController = GetOwningPlayer();
	if (!OwningPlayerController)
		return;

	ANBPlayerController* NBPlayerController = Cast<ANBPlayerController>(OwningPlayerController);
	if (!NBPlayerController || !OwningPlayerController->IsLocalController())
		return;

	NBPlayerController->Server_StartGame(30.0f, 3);
}
