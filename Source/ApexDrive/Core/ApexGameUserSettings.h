#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameUserSettings.h"
#include "Graphics/ApexGraphicsTypes.h"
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
};