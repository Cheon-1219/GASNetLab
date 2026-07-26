// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "GASNetLabAbilitySet.generated.h"

class UGASNetLabAbilitySystemComponent;
class UGASNetLabGameplayAbility;
class UGameplayEffect;

USTRUCT(BlueprintType)
struct FGASNetLabAbilitySetAbility
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGASNetLabGameplayAbility> Ability;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 AbilityLevel = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (Categories = "Input.Ability"))
	FGameplayTag InputTag;
};

USTRUCT(BlueprintType)
struct FGASNetLabAbilitySetEffect
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TSubclassOf<UGameplayEffect> GameplayEffect;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (ClampMin = "0.0"))
	float EffectLevel = 1.0f;
};

/**
 * Data-driven collection of abilities and startup effects for an avatar.
 */
UCLASS(BlueprintType, Const)
class GASNETLAB_API UGASNetLabAbilitySet : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	void GiveToAbilitySystem(UGASNetLabAbilitySystemComponent* AbilitySystemComponent, UObject* SourceObject) const;

private:
	UPROPERTY(EditDefaultsOnly, Category = "Abilities")
	TArray<FGASNetLabAbilitySetAbility> GrantedAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "Effects")
	TArray<FGASNetLabAbilitySetEffect> StartupEffects;
};
