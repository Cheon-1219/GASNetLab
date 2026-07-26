// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayEffectTypes.h"
#include "GNLProjectile.generated.h"

class UPrimitiveComponent;
class UProjectileMovementComponent;
class USphereComponent;

/**
 * Server-authoritative replicated projectile that carries one Gameplay Effect spec.
 */
UCLASS()
class GASNETLAB_API AGNLProjectile : public AActor
{
	GENERATED_BODY()

public:
	AGNLProjectile();

	void InitializeDamageEffectSpec(const FGameplayEffectSpecHandle& InDamageEffectSpecHandle);

private:
	UFUNCTION()
	void HandleOverlap(
		UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor,
		UPrimitiveComponent* OtherComponent,
		int32 OtherBodyIndex,
		bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void HandleProjectileStopped(const FHitResult& ImpactResult);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USphereComponent> CollisionComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Projectile", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	FGameplayEffectSpecHandle DamageEffectSpecHandle;
	bool bHasProcessedOverlap = false;
};
