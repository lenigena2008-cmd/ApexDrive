#include "UI/ApexSettingsWidget.h"
#include "Core/ApexGameUserSettings.h"
#include "Traffic/ApexTrafficManagerActor.h"
#include "Kismet/GameplayStatics.h"

void UApexSettingsWidget::ApplyPreset(EApexGraphicsPreset Preset)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->ApplyGraphicsPreset(Preset);
if (AApexTrafficManagerActor* TrafficMgr = Cast<AApexTrafficManagerActor>(UGameplayStatics::GetActorOfClass(this, AApexTrafficManagerActor::StaticClass())))
{
TrafficMgr->ApplyDensityFromSettings();
}
}
}

void UApexSettingsWidget::ApplyRTX5060TiRecommendedPreset()
{
ApplyPreset(EApexGraphicsPreset::UltraRealistic);
SetResolution(1920, 1080);
SetResolutionScale01(1.0f);
ApplyAndSaveSettings();
}

void UApexSettingsWidget::SetResolution(int32 Width, int32 Height)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetScreenResolution(FIntPoint(FMath::Max(Width, 640), FMath::Max(Height, 360)));
}
}

void UApexSettingsWidget::SetResolutionScale01(float Scale05To10)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetResolutionScaleNormalized(FMath::Clamp(Scale05To10, 0.5f, 1.0f));
}
}

void UApexSettingsWidget::SetDLSSMode(EApexDLSSMode Mode)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetDLSSMode(Mode);
}
}

void UApexSettingsWidget::SetFrameGenerationEnabled(bool bEnabled)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetFrameGenerationEnabled(bEnabled);
}
}

void UApexSettingsWidget::SetReflexMode(EApexReflexMode Mode)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetReflexMode(Mode);
}
}

void UApexSettingsWidget::SetHardwareRayTracingEnabled(bool bEnabled)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetHardwareRayTracingEnabled(bEnabled);
}
}

void UApexSettingsWidget::SetScalabilityLevels(
int32 GlobalIllumination,
int32 Reflections,
int32 Shadows,
int32 Textures,
int32 Foliage,
int32 ViewDistance,
int32 PostProcessing,
int32 AntiAliasing,
int32 WeatherEffects)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetGlobalIlluminationQuality(FMath::Clamp(GlobalIllumination, 0, 3));
Settings->SetReflectionQuality(FMath::Clamp(Reflections, 0, 3));
Settings->SetShadowQuality(FMath::Clamp(Shadows, 0, 3));
Settings->SetTextureQuality(FMath::Clamp(Textures, 0, 3));
Settings->SetFoliageQuality(FMath::Clamp(Foliage, 0, 3));
Settings->SetViewDistanceQuality(FMath::Clamp(ViewDistance, 0, 3));
Settings->SetPostProcessingQuality(FMath::Clamp(PostProcessing, 0, 3));
Settings->SetAntiAliasingQuality(FMath::Clamp(AntiAliasing, 0, 3));
Settings->SetVisualEffectQuality(FMath::Clamp(WeatherEffects, 0, 3));
}
}

void UApexSettingsWidget::SetMotionBlurEnabled(bool bEnabled)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetMotionBlurEnabled(bEnabled);
}
}

void UApexSettingsWidget::SetAmbientOcclusionLevel(int32 Level0To3)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetAmbientOcclusionLevel(Level0To3);
}
}

void UApexSettingsWidget::SetTrafficDensity(EApexTrafficDensity Density)
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->SetTrafficDensity(Density);
}
if (AApexTrafficManagerActor* TrafficMgr = Cast<AApexTrafficManagerActor>(UGameplayStatics::GetActorOfClass(this, AApexTrafficManagerActor::StaticClass())))
{
TrafficMgr->SetTrafficDensity(Density);
}
}

void UApexSettingsWidget::ApplyAndSaveSettings()
{
if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
Settings->ApplySettings(false);
}
}