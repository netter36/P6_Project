#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "NBGameStateBase.generated.h"

UCLASS()
class P6_PROJECT_API ANBGameStateBase : public AGameStateBase
{
	GENERATED_BODY()

public:
	UPROPERTY(Replicated, ReplicatedUsing = OnRep_RemainingTime)
	float RemainingTime = 0.0f;

	ANBGameStateBase();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	UFUNCTION()
	void OnRep_RemainingTime() const;

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_LoginMessage(const FString& InNameString);
};
