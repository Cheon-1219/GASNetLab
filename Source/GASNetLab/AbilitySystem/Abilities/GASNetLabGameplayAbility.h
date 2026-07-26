// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GASNetLabGameplayAbility.generated.h"

/**
 * Base class for locally predicted player abilities.
 *
 * Individual abilities can override these policies in their class defaults.
 */
UCLASS(Abstract, Blueprintable)
class GASNETLAB_API UGASNetLabGameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UGASNetLabGameplayAbility();
};
