// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "GameFramework/GNLPlayerCharacter.h"

#include "AbilitySystem/GASNetLabAbilitySystemComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GNLPlayerState.h"
#include "GameFramework/SpringArmComponent.h"
#include "GASNetLab.h"
#include "GameplayTags/GASNetLabGameplayTags.h"
#include "Input/GASNetLabInputConfig.h"
#include "InputActionValue.h"

AGNLPlayerCharacter::AGNLPlayerCharacter()
{
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
}

UAbilitySystemComponent* AGNLPlayerCharacter::GetAbilitySystemComponent() const
{
	const AGNLPlayerState* GNLPlayerState = GetPlayerState<AGNLPlayerState>();
	return GNLPlayerState ? GNLPlayerState->GetAbilitySystemComponent() : nullptr;
}

void AGNLPlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	InitializeAbilitySystem();
}

void AGNLPlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	InitializeAbilitySystem();
}

void AGNLPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent);
	if (!EnhancedInputComponent || !InputConfig)
	{
		return;
	}

	if (const UInputAction* MoveAction =
		InputConfig->FindNativeInputActionForTag(GASNetLabGameplayTags::Input_Move))
	{
		EnhancedInputComponent->BindAction(
			MoveAction,
			ETriggerEvent::Triggered,
			this,
			&AGNLPlayerCharacter::Move);
	}

	if (const UInputAction* LookAction =
		InputConfig->FindNativeInputActionForTag(GASNetLabGameplayTags::Input_Look))
	{
		EnhancedInputComponent->BindAction(
			LookAction,
			ETriggerEvent::Triggered,
			this,
			&AGNLPlayerCharacter::Look);
	}

	if (const UInputAction* JumpAction =
		InputConfig->FindNativeInputActionForTag(GASNetLabGameplayTags::Input_Jump))
	{
		EnhancedInputComponent->BindAction(
			JumpAction,
			ETriggerEvent::Started,
			this,
			&ACharacter::Jump);
		EnhancedInputComponent->BindAction(
			JumpAction,
			ETriggerEvent::Completed,
			this,
			&ACharacter::StopJumping);
	}

	for (const FGASNetLabInputAction& AbilityInputAction : InputConfig->AbilityInputActions)
	{
		if (!AbilityInputAction.InputAction || !AbilityInputAction.InputTag.IsValid())
		{
			continue;
		}

		EnhancedInputComponent->BindAction(
			AbilityInputAction.InputAction,
			ETriggerEvent::Started,
			this,
			&AGNLPlayerCharacter::AbilityInputTagPressed,
			AbilityInputAction.InputTag);
		EnhancedInputComponent->BindAction(
			AbilityInputAction.InputAction,
			ETriggerEvent::Completed,
			this,
			&AGNLPlayerCharacter::AbilityInputTagReleased,
			AbilityInputAction.InputTag);
		EnhancedInputComponent->BindAction(
			AbilityInputAction.InputAction,
			ETriggerEvent::Canceled,
			this,
			&AGNLPlayerCharacter::AbilityInputTagReleased,
			AbilityInputAction.InputTag);
	}
}

void AGNLPlayerCharacter::InitializeAbilitySystem()
{
	AGNLPlayerState* GNLPlayerState = GetPlayerState<AGNLPlayerState>();
	UGASNetLabAbilitySystemComponent* AbilitySystemComponent =
		GNLPlayerState ? GNLPlayerState->GetGASAbilitySystemComponent() : nullptr;

	if (!AbilitySystemComponent)
	{
		return;
	}

	if (AbilitySystemComponent->GetAvatarActor() != this)
	{
		AbilitySystemComponent->ClearAbilityInput();
	}

	AbilitySystemComponent->InitAbilityActorInfo(GNLPlayerState, this);

	UE_LOG(
		LogGASNetLab,
		Verbose,
		TEXT("Initialized clean GAS actor info. Owner=%s Avatar=%s Authority=%s"),
		*GetNameSafe(GNLPlayerState),
		*GetNameSafe(this),
		HasAuthority() ? TEXT("Server") : TEXT("Client"));

	if (HasAuthority())
	{
		GNLPlayerState->GrantStartupData(DefaultAbilitySet);
	}
}

UGASNetLabAbilitySystemComponent* AGNLPlayerCharacter::GetGASAbilitySystemComponent() const
{
	return Cast<UGASNetLabAbilitySystemComponent>(GetAbilitySystemComponent());
}

void AGNLPlayerCharacter::Move(const FInputActionValue& Value)
{
	if (!Controller)
	{
		return;
	}

	const FVector2D MovementInput = Value.Get<FVector2D>();
	const FRotator ControlRotation = Controller->GetControlRotation();
	const FRotator YawRotation(0.0f, ControlRotation.Yaw, 0.0f);

	AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), MovementInput.Y);
	AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), MovementInput.X);
}

void AGNLPlayerCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D LookInput = Value.Get<FVector2D>();
	AddControllerYawInput(LookInput.X);
	AddControllerPitchInput(LookInput.Y);
}

void AGNLPlayerCharacter::AbilityInputTagPressed(FGameplayTag InputTag)
{
	if (UGASNetLabAbilitySystemComponent* AbilitySystemComponent = GetGASAbilitySystemComponent())
	{
		AbilitySystemComponent->AbilityInputTagPressed(InputTag);
	}
}

void AGNLPlayerCharacter::AbilityInputTagReleased(FGameplayTag InputTag)
{
	if (UGASNetLabAbilitySystemComponent* AbilitySystemComponent = GetGASAbilitySystemComponent())
	{
		AbilitySystemComponent->AbilityInputTagReleased(InputTag);
	}
}
