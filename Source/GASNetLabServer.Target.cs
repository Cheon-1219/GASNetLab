// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class GASNetLabServerTarget : TargetRules
{
	public GASNetLabServerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Server;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("GASNetLab");
	}
}
