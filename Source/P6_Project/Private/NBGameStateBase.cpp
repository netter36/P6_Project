#include "NBGameStateBase.h"

#include "NBPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

ANBGameStateBase::ANBGameStateBase()
{
	bReplicates = true;
}

void ANBGameStateBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ANBGameStateBase, RemainingTime);
}

void ANBGameStateBase::OnRep_RemainingTime() const
{
	if (HasAuthority())
		return;

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!IsValid(PlayerController))
		return;

	ANBPlayerController* Controller = Cast<ANBPlayerController>(PlayerController);
	if (IsValid(Controller))
	{
		Controller->UpdateTimerWidget(RemainingTime);
	}
}

void ANBGameStateBase::Multicast_LoginMessage_Implementation(const FString& InNameString)
{
	if (HasAuthority()) // 서버에서 실행되지 않게
		return;

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (!IsValid(PlayerController))
		return;

	ANBPlayerController* Controller = Cast<ANBPlayerController>(PlayerController);
	if (IsValid(Controller))
	{
		const FString NotificationString = InNameString + TEXT(" has joined the game.");
		UKismetSystemLibrary::PrintString(this, NotificationString, true, true, FLinearColor::Red, 5.0f);
	}
}
