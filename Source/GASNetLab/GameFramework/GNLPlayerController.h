// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GNLPlayerController.generated.h"

class UInputMappingContext;

/**
 * Minimal local-input controller with no UI or platform-specific behavior.
 */
UCLASS()
class GASNETLAB_API AGNLPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UInputMappingContext> DefaultMappingContext;
};
