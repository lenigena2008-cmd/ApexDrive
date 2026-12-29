#pragma once

#include "CoreMinimal.h"
#include "ApexWeatherTypes.generated.h"

UENUM(BlueprintType)
enum class EApexWeatherPreset : uint8
{
Clear      UMETA(DisplayName = "Clear"),
Overcast   UMETA(DisplayName = "Overcast"),
LightRain  UMETA(DisplayName = "Light Rain"),
HeavyRain  UMETA(DisplayName = "Heavy Rain"),
Fog        UMETA(DisplayName = "Fog")
};

UENUM(BlueprintType)
enum class EApexTimePreset : uint8
{
Dawn      UMETA(DisplayName = "Dawn (06:15)"),
Morning   UMETA(DisplayName = "Morning (09:30)"),
Midday    UMETA(DisplayName = "Midday (13:00)"),
Sunset    UMETA(DisplayName = "Sunset (19:30)"),
Twilight  UMETA(DisplayName = "Twilight (21:15)"),
Night     UMETA(DisplayName = "Night (23:30)")
};

USTRUCT(BlueprintType)
struct FApexWeatherState
{
GENERATED_BODY()

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
EApexWeatherPreset WeatherPreset = EApexWeatherPreset::Clear;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
float RainIntensity = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
float TargetRainIntensity = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
float RoadWetness = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
float PuddleCoverage = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
float FogDensity = 0.008f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
float WindSpeedMs = 2.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
float TimeOfDayHours = 10.5f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
float SunElevationDeg = 45.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
float NightFactor = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Weather")
bool bInTunnel = false;
};