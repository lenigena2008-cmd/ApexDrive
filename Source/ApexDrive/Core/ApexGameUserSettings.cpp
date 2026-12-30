#include "Core/ApexGameUserSettings.h"
#include "HAL/IConsoleManager.h"

UApexGameUserSettings::UApexGameUserSettings(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
, CurrentPreset(EApexGraphicsPreset::UltraRealistic)
, DLSSMode(EApexDLSSMode::Quality)
, ReflexMode(EApexReflexMode::On)
, bHardwareRayTracing(false)
, bFrameGeneration(false)
, bMotionBlurEnabled(false)
, AmbientOcclusionLevel(2)
, TrafficDensity(EApexTrafficDensity::Medium)
{
}

UApexGameUserSettings* UApexGameUserSettings::GetApexGameUserSettings()
{
return Cast<UApexGameUserSettings>(UGameUserSettings::GetGameUserSettings());
}

void UApexGameUserSettings::ApplyGraphicsPreset(EApexGraphicsPreset Preset)
{
CurrentPreset = Preset;

switch (Preset)
{
case EApexGraphicsPreset::Performance:
SetGlobalIlluminationQuality(1);
SetReflectionQuality(1);
SetShadowQuality(1);
SetTextureQuality(1);
SetFoliageQuality(1);
SetViewDistanceQuality(1);
SetPostProcessingQuality(1);
SetVisualEffectQuality(1);
SetAntiAliasingQuality(1);
bHardwareRayTracing = false;
bFrameGeneration = false;
bMotionBlurEnabled = false;
AmbientOcclusionLevel = 1;
DLSSMode = EApexDLSSMode::Performance;
TrafficDensity = EApexTrafficDensity::Low;
break;

case EApexGraphicsPreset::UltraRealistic:
SetGlobalIlluminationQuality(2);
SetReflectionQuality(2);
SetShadowQuality(2);
SetTextureQuality(2);
SetFoliageQuality(2);
SetViewDistanceQuality(2);
SetPostProcessingQuality(2);
SetVisualEffectQuality(2);
SetAntiAliasingQuality(2);
bHardwareRayTracing = false;
bFrameGeneration = false;
bMotionBlurEnabled = false;
AmbientOcclusionLevel = 2;
DLSSMode = EApexDLSSMode::Quality;
TrafficDensity = EApexTrafficDensity::Medium;
break;

case EApexGraphicsPreset::ExtremeQuality:
SetGlobalIlluminationQuality(3);
SetReflectionQuality(3);
SetShadowQuality(3);
SetTextureQuality(3);
SetFoliageQuality(3);
SetViewDistanceQuality(3);
SetPostProcessingQuality(3);
SetVisualEffectQuality(3);
SetAntiAliasingQuality(3);
bHardwareRayTracing = true;
bFrameGeneration = false;
bMotionBlurEnabled = false;
AmbientOcclusionLevel = 3;
DLSSMode = EApexDLSSMode::Quality;
TrafficDensity = EApexTrafficDensity::High;
break;
}

ApplyRendererCVars();
ApplySettings(false);
}

void UApexGameUserSettings::SetHardwareRayTracingEnabled(bool bEnabled)
{
bHardwareRayTracing = bEnabled;
ApplyRendererCVars();
}

void UApexGameUserSettings::SetDLSSMode(EApexDLSSMode Mode)
{
DLSSMode = Mode;
ApplyRendererCVars();
}

void UApexGameUserSettings::SetReflexMode(EApexReflexMode Mode)
{
ReflexMode = Mode;
ApplyRendererCVars();
}

void UApexGameUserSettings::SetFrameGenerationEnabled(bool bEnabled)
{
bFrameGeneration = bEnabled;
ApplyRendererCVars();
}

void UApexGameUserSettings::SetMotionBlurEnabled(bool bEnabled)
{
bMotionBlurEnabled = bEnabled;
ApplyRendererCVars();
}

void UApexGameUserSettings::SetAmbientOcclusionLevel(int32 Level0To3)
{
AmbientOcclusionLevel = FMath::Clamp(Level0To3, 0, 3);
ApplyRendererCVars();
}

void UApexGameUserSettings::SetTrafficDensity(EApexTrafficDensity Density)
{
TrafficDensity = Density;
}

void UApexGameUserSettings::ApplyNonResolutionSettings()
{
Super::ApplyNonResolutionSettings();
ApplyRendererCVars();
}

void UApexGameUserSettings::ApplyRendererCVars()
{
if (IConsoleVariable* CVarHWRT = IConsoleManager::Get().FindConsoleVariable(TEXT("r.Lumen.HardwareRayTracing")))
{
CVarHWRT->Set(bHardwareRayTracing ? 1 : 0, ECVF_SetByGameSetting);
}

if (IConsoleVariable* CVarMotionBlur = IConsoleManager::Get().FindConsoleVariable(TEXT("r.MotionBlurQuality")))
{
CVarMotionBlur->Set(bMotionBlurEnabled ? 2 : 0, ECVF_SetByGameSetting);
}

if (IConsoleVariable* CVarAO = IConsoleManager::Get().FindConsoleVariable(TEXT("r.AmbientOcclusionLevels")))
{
CVarAO->Set(AmbientOcclusionLevel, ECVF_SetByGameSetting);
}

// NVIDIA plugin CVars are checked safely at runtime until official UE 5.5 plugins are installed in Phase 7
if (IConsoleVariable* CVarDLSS = IConsoleManager::Get().FindConsoleVariable(TEXT("r.NGX.DLSS.Enable")))
{
CVarDLSS->Set(DLSSMode != EApexDLSSMode::Off ? 1 : 0, ECVF_SetByGameSetting);
}

if (IConsoleVariable* CVarReflex = IConsoleManager::Get().FindConsoleVariable(TEXT("r.Streamline.Reflex.Mode")))
{
int32 ReflexValue = 0;
if (ReflexMode == EApexReflexMode::On) ReflexValue = 1;
else if (ReflexMode == EApexReflexMode::OnPlusBoost) ReflexValue = 3;
CVarReflex->Set(ReflexValue, ECVF_SetByGameSetting);
}
}