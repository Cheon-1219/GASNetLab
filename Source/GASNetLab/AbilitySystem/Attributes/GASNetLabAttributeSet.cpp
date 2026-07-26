// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "AbilitySystem/Attributes/GASNetLabAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "Net/UnrealNetwork.h"

UGASNetLabAttributeSet::UGASNetLabAttributeSet()
{
}

void UGASNetLabAttributeSet::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(UGASNetLabAttributeSet, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(UGASNetLabAttributeSet, MaxHealth, COND_None, REPNOTIFY_Always);
}

void UGASNetLabAttributeSet::PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);

	if (Data.EvaluatedData.Attribute == GetHealthAttribute())
	{
		SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));
	}
	else if (Data.EvaluatedData.Attribute == GetMaxHealthAttribute())
	{
		SetMaxHealth(FMath::Max(GetMaxHealth(), 0.0f));
		SetHealth(FMath::Clamp(GetHealth(), 0.0f, GetMaxHealth()));
	}
	else if (Data.EvaluatedData.Attribute == GetIncomingDamageAttribute())
	{
		const float DamageToApply = FMath::Max(GetIncomingDamage(), 0.0f);
		SetIncomingDamage(0.0f);

		if (DamageToApply > 0.0f)
		{
			SetHealth(FMath::Clamp(GetHealth() - DamageToApply, 0.0f, GetMaxHealth()));
		}
	}
}

void UGASNetLabAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UGASNetLabAttributeSet, Health, OldHealth);
}

void UGASNetLabAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UGASNetLabAttributeSet, MaxHealth, OldMaxHealth);
}
