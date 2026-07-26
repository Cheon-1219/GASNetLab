// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GASNetLabInputConfig.generated.h"

class UInputAction;

USTRUCT(BlueprintType)
struct FGASNetLabInputAction
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UInputAction> InputAction = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "Input"))
	FGameplayTag InputTag;
};

/**
 * Maps Enhanced Input actions to semantic gameplay tags.
 */
UCLASS(BlueprintType, Const)
class GASNETLAB_API UGASNetLabInputConfig : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	const UInputAction* FindNativeInputActionForTag(const FGameplayTag& InputTag) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Native Input")
	TArray<FGASNetLabInputAction> NativeInputActions;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability Input")
	TArray<FGASNetLabInputAction> AbilityInputActions;
};
