// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#pragma once

#include "AbilitySystemInterface.h"
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GNLPlayerCharacter.generated.h"

class UAbilitySystemComponent;
class UCameraComponent;
class UGASNetLabAbilitySet;
class UGASNetLabAbilitySystemComponent;
class UGASNetLabInputConfig;
class USpringArmComponent;
struct FGameplayTag;
struct FInputActionValue;

/**
 * Clean third-person avatar containing only movement, camera, input and GAS integration.
 */
UCLASS()
class GASNETLAB_API AGNLPlayerCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AGNLPlayerCharacter();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
	void InitializeAbilitySystem();
	UGASNetLabAbilitySystemComponent* GetGASAbilitySystemComponent() const;

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void AbilityInputTagPressed(FGameplayTag InputTag);
	void AbilityInputTagReleased(FGameplayTag InputTag);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> FollowCamera;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GAS", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UGASNetLabAbilitySet> DefaultAbilitySet;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UGASNetLabInputConfig> InputConfig;
};
