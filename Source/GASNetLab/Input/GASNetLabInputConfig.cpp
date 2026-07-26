// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "Input/GASNetLabInputConfig.h"

const UInputAction* UGASNetLabInputConfig::FindNativeInputActionForTag(const FGameplayTag& InputTag) const
{
	for (const FGASNetLabInputAction& InputAction : NativeInputActions)
	{
		if (InputAction.InputAction && InputAction.InputTag.MatchesTagExact(InputTag))
		{
			return InputAction.InputAction;
		}
	}

	return nullptr;
}
