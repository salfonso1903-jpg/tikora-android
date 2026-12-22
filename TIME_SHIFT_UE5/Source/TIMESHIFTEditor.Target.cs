using UnrealBuildTool;
using System.Collections.Generic;

public class TIMESHIFTEditorTarget : TargetRules
{
    public TIMESHIFTEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_5;
        ExtraModuleNames.Add("TIMESHIFT");
    }
}