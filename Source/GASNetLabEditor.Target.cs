// Copyright (c) 2026 Cheon Myeongjun. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class GASNetLabEditorTarget : TargetRules
{
	public GASNetLabEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("GASNetLab");
	}
}
