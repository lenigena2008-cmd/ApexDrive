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
// Desactive par defaut pour eviter le depassement des 8 Go de VRAM sous pluie/trafic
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
IConsoleManager& CM = IConsoleManager::Get();

if (IConsoleVariable* CVarHWRT = CM.FindConsoleVariable(TEXT("r.Lumen.HardwareRayTracing")))
{
CVarHWRT->Set(bHardwareRayTracing ? 1 : 0, ECVF_SetByGameSetting);
}

if (IConsoleVariable* CVarMotionBlur = CM.FindConsoleVariable(TEXT("r.MotionBlurQuality")))
{
CVarMotionBlur->Set(bMotionBlurEnabled ? 2 : 0, ECVF_SetByGameSetting);
}

if (IConsoleVariable* CVarAO = CM.FindConsoleVariable(TEXT("r.AmbientOcclusionLevels")))
{
CVarAO->Set(AmbientOcclusionLevel, ECVF_SetByGameSetting);
}

// Budget VRAM / VSM synchronise avec le preset courant (RTX 5060 Ti 8 Go)
if (IConsoleVariable* CVarPool = CM.FindConsoleVariable(TEXT("r.Streaming.PoolSize")))
{
int32 PoolMB = 3200;
if (CurrentPreset == EApexGraphicsPreset::Performance) PoolMB = 2500;
else if (CurrentPreset == EApexGraphicsPreset::ExtremeQuality) PoolMB = 4000;
CVarPool->Set(PoolMB, ECVF_SetByGameSetting);
}

if (IConsoleVariable* CVarVSM = CM.FindConsoleVariable(TEXT("r.Shadow.Virtual.MaxPhysicalPages")))
{
int32 Pages = 2048;
if (CurrentPreset == EApexGraphicsPreset::Performance) Pages = 1024;
else if (CurrentPreset == EApexGraphicsPreset::ExtremeQuality) Pages = 3072;
CVarVSM->Set(Pages, ECVF_SetByGameSetting);
}

// DLSS Super Resolution (if official UE 5.5 plugin CVars are present) + TSR fallback
IConsoleVariable* CVarDLSS = CM.FindConsoleVariable(TEXT("r.NGX.DLSS.Enable"));
IConsoleVariable* CVarScreenPct = CM.FindConsoleVariable(TEXT("r.ScreenPercentage"));

if (CVarDLSS)
{
const bool bEnableDLSS = (DLSSMode != EApexDLSSMode::Off);
CVarDLSS->Set(bEnableDLSS ? 1 : 0, ECVF_SetByGameSetting);

// Evite le double downscale : DLSS pilote sa propre resolution interne
if (CVarScreenPct && bEnableDLSS)
{
CVarScreenPct->Set(100.0f, ECVF_SetByGameSetting);
}

// Remarque : verifier les valeurs exactes de r.NGX.DLSS.Quality dans la console UE (?r.NGX.DLSS.Quality)
// apres installation du plugin NVIDIA correspondant a votre version exacte de UE 5.5.
if (bEnableDLSS)
{
if (IConsoleVariable* CVarDLSSQuality = CM.FindConsoleVariable(TEXT("r.NGX.DLSS.Quality")))
{
int32 QualityVal = 2; // MaxQuality (convention courante NGX)
if (DLSSMode == EApexDLSSMode::Performance) QualityVal = 0;
else if (DLSSMode == EApexDLSSMode::Balanced) QualityVal = 1;
CVarDLSSQuality->Set(QualityVal, ECVF_SetByGameSetting);
}
}
}
else if (CVarScreenPct)
{
// Fallback propre sous TSR tant que le plugin DLSS n'est pas installe
float TSRPct = 100.0f;
switch (DLSSMode)
{
case EApexDLSSMode::Performance: TSRPct = 50.0f; break;
case EApexDLSSMode::Balanced:    TSRPct = 58.0f; break;
case EApexDLSSMode::Quality:     TSRPct = 67.0f; break;
case EApexDLSSMode::Off:
default:                         TSRPct = 100.0f; break;
}
CVarScreenPct->Set(TSRPct, ECVF_SetByGameSetting);
}

if (IConsoleVariable* CVarDLSSG = CM.FindConsoleVariable(TEXT("r.Streamline.DLSSG.Enable")))
{
CVarDLSSG->Set(bFrameGeneration ? 1 : 0, ECVF_SetByGameSetting);
}

if (IConsoleVariable* CVarReflex = CM.FindConsoleVariable(TEXT("r.Streamline.Reflex.Mode")))
{
// Convention Streamline courante : 0 = Off, 1 = On, 3 = On + Boost (a verifier localement avec la doc du plugin installe)
int32 ReflexValue = 0;
if (ReflexMode == EApexReflexMode::On) ReflexValue = 1;
else if (ReflexMode == EApexReflexMode::OnPlusBoost) ReflexValue = 3;
CVarReflex->Set(ReflexValue, ECVF_SetByGameSetting);
}
}