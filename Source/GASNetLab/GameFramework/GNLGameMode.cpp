// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "GameFramework/GNLGameMode.h"

#include "GameFramework/GNLPlayerCharacter.h"
#include "GameFramework/GNLPlayerController.h"
#include "GameFramework/GNLPlayerState.h"

AGNLGameMode::AGNLGameMode()
{
	DefaultPawnClass = AGNLPlayerCharacter::StaticClass();
	PlayerControllerClass = AGNLPlayerController::StaticClass();
	PlayerStateClass = AGNLPlayerState::StaticClass();
}
