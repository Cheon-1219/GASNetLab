// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GASNetLabAbilitySystemComponent.generated.h"

/**
 * Project-wide Ability System Component.
 *
 * Gameplay-specific input and ability activation behavior will be added here
 * without coupling it to the player character.
 */
UCLASS()
class GASNETLAB_API UGASNetLabAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	void AbilityInputTagPressed(const FGameplayTag& InputTag);
	void AbilityInputTagReleased(const FGameplayTag& InputTag);
	void ClearAbilityInput();
};
