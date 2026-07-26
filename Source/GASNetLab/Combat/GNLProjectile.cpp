// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "Combat/GNLProjectile.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystemComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

AGNLProjectile::AGNLProjectile()
{
	bReplicates = true;
	SetReplicateMovement(true);
	InitialLifeSpan = 5.0f;

	CollisionComponent = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionComponent"));
	SetRootComponent(CollisionComponent);
	CollisionComponent->InitSphereRadius(12.0f);
	CollisionComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionComponent->SetCollisionObjectType(ECC_WorldDynamic);
	CollisionComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollisionComponent->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionComponent->SetGenerateOverlapEvents(true);
	CollisionComponent->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::HandleOverlap);

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->SetUpdatedComponent(CollisionComponent);
	ProjectileMovement->InitialSpeed = 2000.0f;
	ProjectileMovement->MaxSpeed = 2000.0f;
	ProjectileMovement->ProjectileGravityScale = 0.0f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->OnProjectileStop.AddDynamic(this, &ThisClass::HandleProjectileStopped);
}

void AGNLProjectile::InitializeDamageEffectSpec(const FGameplayEffectSpecHandle& InDamageEffectSpecHandle)
{
	if (HasAuthority())
	{
		DamageEffectSpecHandle = InDamageEffectSpecHandle;
	}
}

void AGNLProjectile::HandleOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComponent,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (!HasAuthority() || bHasProcessedOverlap || !IsValid(OtherActor))
	{
		return;
	}

	if (OtherActor == GetOwner() || OtherActor == GetInstigator())
	{
		return;
	}

	bHasProcessedOverlap = true;

	if (DamageEffectSpecHandle.IsValid())
	{
		if (UAbilitySystemComponent* TargetAbilitySystem =
			UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(OtherActor))
		{
			FVector ImpactLocation = GetActorLocation();
			FVector ImpactNormal = -GetActorForwardVector();
			if (bFromSweep && !SweepResult.ImpactPoint.IsNearlyZero())
			{
				ImpactLocation = FVector(SweepResult.ImpactPoint);
			}
			if (bFromSweep && !SweepResult.ImpactNormal.IsNearlyZero())
			{
				ImpactNormal = FVector(SweepResult.ImpactNormal);
			}
			FHitResult GameplayCueHitResult(
				OtherActor,
				OtherComponent,
				ImpactLocation,
				ImpactNormal);
			// Burst placement only consumes the HitResult when it represents a
			// blocking hit. Pawn collision is overlap-based in this projectile,
			// so explicitly mark the synthesized hit as blocking for Cue placement.
			GameplayCueHitResult.bBlockingHit = true;

			DamageEffectSpecHandle.Data->GetContext().AddHitResult(GameplayCueHitResult, true);
			TargetAbilitySystem->ApplyGameplayEffectSpecToSelf(*DamageEffectSpecHandle.Data.Get());
		}
	}

	Destroy();
}

void AGNLProjectile::HandleProjectileStopped(const FHitResult& ImpactResult)
{
	if (HasAuthority())
	{
		Destroy();
	}
}
