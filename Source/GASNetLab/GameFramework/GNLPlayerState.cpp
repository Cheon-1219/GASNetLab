// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "GameFramework/GNLPlayerState.h"

#include "AbilitySystem/Attributes/GASNetLabAttributeSet.h"
#include "AbilitySystem/Data/GASNetLabAbilitySet.h"
#include "AbilitySystem/GASNetLabAbilitySystemComponent.h"

AGNLPlayerState::AGNLPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UGASNetLabAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UGASNetLabAttributeSet>(TEXT("AttributeSet"));

	SetNetUpdateFrequency(100.0f);
}

UAbilitySystemComponent* AGNLPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UGASNetLabAbilitySystemComponent* AGNLPlayerState::GetGASAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

const UGASNetLabAttributeSet* AGNLPlayerState::GetAttributeSet() const
{
	return AttributeSet;
}

void AGNLPlayerState::GrantStartupData(const UGASNetLabAbilitySet* AbilitySet)
{
	if (!HasAuthority() || bStartupDataGranted || !IsValid(AbilitySet))
	{
		return;
	}

	bStartupDataGranted = true;
	AbilitySet->GiveToAbilitySystem(AbilitySystemComponent, this);
}
