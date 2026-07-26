// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "AbilitySystem/Abilities/GASNetLabGameplayAbility.h"

UGASNetLabGameplayAbility::UGASNetLabGameplayAbility()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}
