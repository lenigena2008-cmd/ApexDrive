#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "Graphics/ApexGraphicsTypes.h"
#include "Traffic/ApexTrafficTypes.h"
#include "ApexGameUserSettings.generated.h"

UCLASS(config = GameUserSettings)
class APEXDRIVE_API UApexGameUserSettings : public UGameUserSettings
{
GENERATED_BODY()

public:
UApexGameUserSettings(const FObjectInitializer& ObjectInitializer);

UFUNCTION(BlueprintCallable, Category = "Apex|Graphics")
static UApexGameUserSettings* GetApexGameUserSettings();

UFUNCTION(BlueprintCallable, Category = "Apex|Graphics")
void ApplyGraphicsPreset(EApexGraphicsPreset Preset);

UFUNCTION(BlueprintPure, Category = "Apex|Graphics")
EApexGraphicsPreset GetGraphicsPreset() const { return CurrentPreset; }

UFUNCTION(BlueprintCallable, Category = "Apex|Graphics")
void SetHardwareRayTracingEnabled(bool bEnabled);

UFUNCTION(BlueprintPure, Category = "Apex|Graphics")
bool IsHardwareRayTracingEnabled() const { return bHardwareRayTracing; }

UFUNCTION(BlueprintCallable, Category = "Apex|Graphics")
void SetDLSSMode(EApexDLSSMode Mode);

UFUNCTION(BlueprintPure, Category = "Apex|Graphics")
EApexDLSSMode GetDLSSMode() const { return DLSSMode; }

UFUNCTION(BlueprintCallable, Category = "Apex|Graphics")
void SetReflexMode(EApexReflexMode Mode);

UFUNCTION(BlueprintPure, Category = "Apex|Graphics")
EApexReflexMode GetReflexMode() const { return ReflexMode; }

UFUNCTION(BlueprintCallable, Category = "Apex|Graphics")
void SetFrameGenerationEnabled(bool bEnabled);

UFUNCTION(BlueprintPure, Category = "Apex|Graphics")
bool IsFrameGenerationEnabled() const { return bFrameGeneration; }

UFUNCTION(BlueprintCallable, Category = "Apex|Graphics")
void SetMotionBlurEnabled(bool bEnabled);

UFUNCTION(BlueprintPure, Category = "Apex|Graphics")
bool IsMotionBlurEnabled() const { return bMotionBlurEnabled; }

UFUNCTION(BlueprintCallable, Category = "Apex|Graphics")
void SetAmbientOcclusionLevel(int32 Level0To3);

UFUNCTION(BlueprintPure, Category = "Apex|Graphics")
int32 GetAmbientOcclusionLevel() const { return AmbientOcclusionLevel; }

UFUNCTION(BlueprintCallable, Category = "Apex|Traffic")
void SetTrafficDensity(EApexTrafficDensity Density);

UFUNCTION(BlueprintPure, Category = "Apex|Traffic")
EApexTrafficDensity GetTrafficDensity() const { return TrafficDensity; }

virtual void ApplyNonResolutionSettings() override;

protected:
void ApplyRendererCVars();

UPROPERTY(config)
EApexGraphicsPreset CurrentPreset;

UPROPERTY(config)
EApexDLSSMode DLSSMode;

UPROPERTY(config)
EApexReflexMode ReflexMode;

UPROPERTY(config)
bool bHardwareRayTracing;

UPROPERTY(config)
bool bFrameGeneration;

UPROPERTY(config)
bool bMotionBlurEnabled;

UPROPERTY(config)
int32 AmbientOcclusionLevel;

UPROPERTY(config)
EApexTrafficDensity TrafficDensity;
};