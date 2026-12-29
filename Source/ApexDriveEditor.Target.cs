using UnrealBuildTool;
using System.Collections.Generic;

public class ApexDriveEditorTarget : TargetRules
{
public ApexDriveEditorTarget(TargetInfo Target) : base(Target)
{
Type = TargetType.Editor;
DefaultBuildSettings = BuildSettingsVersion.V5;
IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
ExtraModuleNames.Add("ApexDrive");
}
}