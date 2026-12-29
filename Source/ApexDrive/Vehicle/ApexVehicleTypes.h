#pragma once

#include "CoreMinimal.h"
#include "ApexVehicleTypes.generated.h"

UENUM(BlueprintType)
enum class EApexCameraMode : uint8
{
Cockpit     UMETA(DisplayName = "Cockpit"),
Dashboard   UMETA(DisplayName = "Dashboard"),
Hood        UMETA(DisplayName = "Hood"),
Chase       UMETA(DisplayName = "Chase"),
Cinematic   UMETA(DisplayName = "Cinematic")
};

UENUM(BlueprintType)
enum class EApexTurnSignal : uint8
{
Off         UMETA(DisplayName = "Off"),
Left        UMETA(DisplayName = "Left"),
Right       UMETA(DisplayName = "Right"),
Hazard      UMETA(DisplayName = "Hazard")
};

UENUM(BlueprintType)
enum class EApexDriveSurface : uint8
{
DryAsphalt  UMETA(DisplayName = "Dry Asphalt"),
WetAsphalt  UMETA(DisplayName = "Wet Asphalt"),
Puddle      UMETA(DisplayName = "Puddle"),
Cobblestone UMETA(DisplayName = "Cobblestone"),
Gravel      UMETA(DisplayName = "Gravel"),
Grass       UMETA(DisplayName = "Grass")
};

USTRUCT(BlueprintType)
struct FApexVehicleTelemetry
{
GENERATED_BODY()

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
float SpeedKmh = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
float RPM = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
float MaxRPM = 8500.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
int32 Gear = 0;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
bool bAutomaticTransmission = true;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
float ThrottleInput = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
float BrakeInput = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
float SteeringInput = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
float GripMultiplier = 1.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
float RoadWetness = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
bool bABSActive = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
bool bTCSActive = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
bool bESCActive = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
bool bHeadlightsOn = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
bool bHighBeamsOn = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
bool bBrakeLightsOn = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
bool bTurnSignalBlinkOn = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
EApexTurnSignal TurnSignal = EApexTurnSignal::Off;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
int32 WiperLevel = 0;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
float WiperAngleDeg = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
EApexDriveSurface CurrentSurface = EApexDriveSurface::DryAsphalt;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Telemetry")
EApexCameraMode ActiveCamera = EApexCameraMode::Chase;
};