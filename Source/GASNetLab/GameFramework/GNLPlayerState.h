// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#pragma once

#include "AbilitySystemInterface.h"
#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "GNLPlayerState.generated.h"

class UGASNetLabAbilitySet;
class UGASNetLabAbilitySystemComponent;
class UGASNetLabAttributeSet;

/**
 * Persistent GAS owner for a network player.
 */
UCLASS()
class GASNETLAB_API AGNLPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AGNLPlayerState();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UFUNCTION(BlueprintPure, Category = "GAS")
	UGASNetLabAbilitySystemComponent* GetGASAbilitySystemComponent() const;

	UFUNCTION(BlueprintPure, Category = "GAS")
	const UGASNetLabAttributeSet* GetAttributeSet() const;

	void GrantStartupData(const UGASNetLabAbilitySet* AbilitySet);

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UGASNetLabAbilitySystemComponent> AbilitySystemComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UGASNetLabAttributeSet> AttributeSet;

	bool bStartupDataGranted = false;
};
