// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "AbilitySystem/Abilities/GNLProjectileAbility.h"

#include "AbilitySystemComponent.h"
#include "Combat/GNLProjectile.h"
#include "Engine/World.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "GameplayTags/GASNetLabGameplayTags.h"
#include "Kismet/GameplayStatics.h"

void UGNLProjectileAbility::ActivateAbility(
	const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	bool bProjectileSpawned = true;
	if (HasAuthority(&ActivationInfo))
	{
		bProjectileSpawned = SpawnProjectile();
	}
	else
	{
		// Execute the cosmetic burst on the predicting client. The server executes
		// the same cue after a successful spawn; GAS uses the prediction key to
		// suppress the returning multicast on this client while remote clients see it.
		ExecuteMuzzleCue();
	}

	EndAbility(Handle, ActorInfo, ActivationInfo, true, !bProjectileSpawned);
}

bool UGNLProjectileAbility::SpawnProjectile() const
{
	AActor* AvatarActor = GetAvatarActorFromActorInfo();
	APawn* AvatarPawn = Cast<APawn>(AvatarActor);
	UWorld* World = AvatarActor ? AvatarActor->GetWorld() : nullptr;

	if (!AvatarPawn || !World || !ProjectileClass || !DamageGameplayEffectClass)
	{
		return false;
	}

	const float DamageAtLevel = DamageMagnitude.GetValueAtLevel(GetAbilityLevel());
	if (DamageAtLevel <= 0.0f)
	{
		return false;
	}

	FGameplayEffectSpecHandle DamageEffectSpec =
		MakeOutgoingGameplayEffectSpec(DamageGameplayEffectClass, GetAbilityLevel());
	if (!DamageEffectSpec.IsValid())
	{
		return false;
	}

	DamageEffectSpec.Data->SetSetByCallerMagnitude(
		GASNetLabGameplayTags::Data_Damage,
		DamageAtLevel);

	FRotator AimRotation = AvatarPawn->GetActorRotation();
	if (const AController* Controller = AvatarPawn->GetController())
	{
		AimRotation = Controller->GetControlRotation();
	}

	const FVector SpawnLocation =
		AvatarPawn->GetActorLocation() + AimRotation.RotateVector(ProjectileSpawnOffset);
	const FTransform SpawnTransform(AimRotation, SpawnLocation);

	AGNLProjectile* Projectile = World->SpawnActorDeferred<AGNLProjectile>(
		ProjectileClass,
		SpawnTransform,
		AvatarPawn,
		AvatarPawn,
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

	if (!Projectile)
	{
		return false;
	}

	Projectile->InitializeDamageEffectSpec(DamageEffectSpec);
	UGameplayStatics::FinishSpawningActor(Projectile, SpawnTransform);

	ExecuteMuzzleCue();

	return true;
}

void UGNLProjectileAbility::ExecuteMuzzleCue() const
{
	APawn* AvatarPawn = Cast<APawn>(GetAvatarActorFromActorInfo());
	if (!AvatarPawn)
	{
		return;
	}

	FRotator AimRotation = AvatarPawn->GetActorRotation();
	if (const AController* Controller = AvatarPawn->GetController())
	{
		AimRotation = Controller->GetControlRotation();
	}

	const FVector SpawnLocation =
		AvatarPawn->GetActorLocation() + AimRotation.RotateVector(ProjectileSpawnOffset);

	if (UAbilitySystemComponent* AbilitySystem = GetAbilitySystemComponentFromActorInfo())
	{
		FGameplayCueParameters CueParameters;
		CueParameters.Location = SpawnLocation;
		CueParameters.Normal = AimRotation.Vector();
		CueParameters.RawMagnitude = DamageMagnitude.GetValueAtLevel(GetAbilityLevel());
		CueParameters.Instigator = AvatarPawn;
		CueParameters.EffectCauser = AvatarPawn;
		CueParameters.SourceObject = AvatarPawn;

		AbilitySystem->ExecuteGameplayCue(
			GASNetLabGameplayTags::GameplayCue_Ability_Primary_Muzzle,
			CueParameters);
	}
}
