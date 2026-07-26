// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

#include "GameplayTags/GASNetLabGameplayTags.h"

namespace GASNetLabGameplayTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Move, "Input.Move", "Character movement input");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Look, "Input.Look", "Character camera look input");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Input_Jump, "Input.Jump", "Character jump input");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		Input_Ability_Primary,
		"Input.Ability.Primary",
		"Primary gameplay ability input");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Data_Damage, "Data.Damage", "Set By Caller damage magnitude");

	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		GameplayCue_Ability_Primary_Muzzle,
		"GameplayCue.Ability.Primary.Muzzle",
		"Cosmetic presentation for a successful primary projectile launch");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(
		GameplayCue_Projectile_Impact,
		"GameplayCue.Projectile.Impact",
		"Cosmetic presentation for a projectile impact");
}
