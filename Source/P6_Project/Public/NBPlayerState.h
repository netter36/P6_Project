#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "NBPlayerState.generated.h"

UCLASS()
class P6_PROJECT_API ANBPlayerState : public APlayerState
{
	GENERATED_BODY()

public:
	UPROPERTY(Replicated)
	FString PlayerNameString = TEXT("");

	UPROPERTY(Replicated)
	int32 CurrentGuessCount = 0;

	UPROPERTY(Replicated)
	int32 MaxGuessCount = 3;

	int32 Index = -1;

	ANBPlayerState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
};
