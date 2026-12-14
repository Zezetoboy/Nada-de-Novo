using UnrealBuildTool;
using System.Collections.Generic;

public class NDNTarget : TargetRules
{
	public NDNTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("NDN");
	}
}
