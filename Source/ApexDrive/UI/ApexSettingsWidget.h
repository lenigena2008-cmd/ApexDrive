#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Graphics/ApexGraphicsTypes.h"
#include "Traffic/ApexTrafficTypes.h"
#include "ApexSettingsWidget.generated.h"

UCLASS(Abstract)
class APEXDRIVE_API UApexSettingsWidget : public UUserWidget
{
GENERATED_BODY()

public:
UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void ApplyPreset(EApexGraphicsPreset Preset);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void ApplyRTX5060TiRecommendedPreset();

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetResolution(int32 Width, int32 Height);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetResolutionScale01(float Scale05To10);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetDLSSMode(EApexDLSSMode Mode);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetFrameGenerationEnabled(bool bEnabled);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetReflexMode(EApexReflexMode Mode);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetHardwareRayTracingEnabled(bool bEnabled);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetScalabilityLevels(
int32 GlobalIllumination,
int32 Reflections,
int32 Shadows,
int32 Textures,
int32 Foliage,
int32 ViewDistance,
int32 PostProcessing,
int32 AntiAliasing,
int32 WeatherEffects);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetMotionBlurEnabled(bool bEnabled);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetAmbientOcclusionLevel(int32 Level0To3);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void SetTrafficDensity(EApexTrafficDensity Density);

UFUNCTION(BlueprintCallable, Category = "Apex|Settings")
void ApplyAndSaveSettings();
};