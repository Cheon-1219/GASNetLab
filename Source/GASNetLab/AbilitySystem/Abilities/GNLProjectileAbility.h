// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#pragma once

#include "AbilitySystem/Abilities/GASNetLabGameplayAbility.h"
#include "ScalableFloat.h"
#include "GNLProjectileAbility.generated.h"

class AGNLProjectile;
class UGameplayEffect;

/**
 * Locally predicted activation with a server-authoritative gameplay projectile.
 */
UCLASS(Abstract, Blueprintable)
class GASNETLAB_API UGNLProjectileAbility : public UGASNetLabGameplayAbility
{
	GENERATED_BODY()

public:
	virtual void ActivateAbility(
		const FGameplayAbilitySpecHandle Handle,
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;

private:
	bool SpawnProjectile() const;
	void ExecuteMuzzleCue() const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AGNLProjectile> ProjectileClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage", meta = (AllowPrivateAccess = "true"))
	TSubclassOf<UGameplayEffect> DamageGameplayEffectClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Damage", meta = (AllowPrivateAccess = "true"))
	FScalableFloat DamageMagnitude;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Projectile", meta = (AllowPrivateAccess = "true"))
	FVector ProjectileSpawnOffset = FVector(100.0f, 0.0f, 50.0f);
};
