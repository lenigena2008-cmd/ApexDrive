#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "Weather/ApexWeatherTypes.h"
#include "Visual/ApexVisualTypes.h"
#include "ApexGameInstance.generated.h"

UCLASS()
class APEXDRIVE_API UApexGameInstance : public UGameInstance
{
GENERATED_BODY()

public:
UFUNCTION(BlueprintCallable, Category = "Apex|Session")
void SetPendingWeatherAndTime(EApexWeatherPreset Weather, EApexTimePreset TimePreset);

UFUNCTION(BlueprintCallable, Category = "Apex|Session")
void ClearPendingSessionOverrides();

UFUNCTION(BlueprintPure, Category = "Apex|Session")
static float TimePresetToHours(EApexTimePreset Preset);

UPROPERTY(BlueprintReadWrite, Category = "Apex|Session")
bool bHasPendingSessionOverrides = false;

UPROPERTY(BlueprintReadWrite, Category = "Apex|Session")
EApexWeatherPreset PendingWeatherPreset = EApexWeatherPreset::Clear;

UPROPERTY(BlueprintReadWrite, Category = "Apex|Session")
EApexTimePreset PendingTimePreset = EApexTimePreset::Morning;

UPROPERTY(BlueprintReadWrite, Category = "Apex|Session")
EApexCarPaintFinish SelectedPaintFinish = EApexCarPaintFinish::Metallic;

UPROPERTY(BlueprintReadWrite, Category = "Apex|Session")
FLinearColor SelectedPaintColor = FLinearColor(0.055f, 0.11f, 0.21f, 1.0f);
};