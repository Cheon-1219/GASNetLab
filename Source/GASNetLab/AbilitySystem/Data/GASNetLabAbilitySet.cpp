// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "AbilitySystem/Data/GASNetLabAbilitySet.h"

#include "AbilitySystem/Abilities/GASNetLabGameplayAbility.h"
#include "AbilitySystem/GASNetLabAbilitySystemComponent.h"
#include "GameplayEffect.h"

void UGASNetLabAbilitySet::GiveToAbilitySystem(
	UGASNetLabAbilitySystemComponent* AbilitySystemComponent,
	UObject* SourceObject) const
{
	if (!IsValid(AbilitySystemComponent) || !AbilitySystemComponent->IsOwnerActorAuthoritative())
	{
		return;
	}

	for (const FGASNetLabAbilitySetEffect& EffectToApply : StartupEffects)
	{
		if (!EffectToApply.GameplayEffect)
		{
			continue;
		}

		FGameplayEffectContextHandle EffectContext = AbilitySystemComponent->MakeEffectContext();
		EffectContext.AddSourceObject(SourceObject);

		const UGameplayEffect* GameplayEffect = EffectToApply.GameplayEffect->GetDefaultObject<UGameplayEffect>();
		AbilitySystemComponent->ApplyGameplayEffectToSelf(GameplayEffect, EffectToApply.EffectLevel, EffectContext);
	}

	for (const FGASNetLabAbilitySetAbility& AbilityToGrant : GrantedAbilities)
	{
		if (!AbilityToGrant.Ability)
		{
			continue;
		}

		FGameplayAbilitySpec AbilitySpec(
			AbilityToGrant.Ability,
			FMath::Max(AbilityToGrant.AbilityLevel, 1),
			INDEX_NONE,
			SourceObject);

		if (AbilityToGrant.InputTag.IsValid())
		{
			AbilitySpec.GetDynamicSpecSourceTags().AddTag(AbilityToGrant.InputTag);
		}

		AbilitySystemComponent->GiveAbility(AbilitySpec);
	}
}
