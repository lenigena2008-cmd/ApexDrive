#include "Visual/ApexVehicleMaterialComponent.h"
#include "Vehicle/ApexSportsCarPawn.h"
#include "Components/MeshComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Engine/World.h"

UApexVehicleMaterialComponent::UApexVehicleMaterialComponent()
{
PrimaryComponentTick.bCanEverTick = false;
}

void UApexVehicleMaterialComponent::BeginPlay()
{
Super::BeginPlay();

if (AApexSportsCarPawn* OwnerCar = Cast<AApexSportsCarPawn>(GetOwner()))
{
InitializeMaterials(OwnerCar->GetMesh());
OwnerCar->OnTelemetryUpdated.AddDynamic(this, &UApexVehicleMaterialComponent::HandleTelemetryUpdated);
}
}

UMaterialInstanceDynamic* UApexVehicleMaterialComponent::CreateSafeMID(UMeshComponent* Mesh, int32 SlotIndex) const
{
if (!Mesh || SlotIndex < 0 || SlotIndex >= Mesh->GetNumMaterials())
{
return nullptr;
}
return Mesh->CreateDynamicMaterialInstance(SlotIndex);
}

void UApexVehicleMaterialComponent::InitializeMaterials(UMeshComponent* TargetMesh)
{
if (!TargetMesh)
{
return;
}

PaintMID = CreateSafeMID(TargetMesh, PaintSlotIndex);
HeadlightMID = CreateSafeMID(TargetMesh, HeadlightSlotIndex);
BrakeLightMID = CreateSafeMID(TargetMesh, BrakeLightSlotIndex);
TurnLeftMID = CreateSafeMID(TargetMesh, TurnLeftSlotIndex);
TurnRightMID = CreateSafeMID(TargetMesh, TurnRightSlotIndex);
BrakeDiscMID = CreateSafeMID(TargetMesh, BrakeDiscSlotIndex);
WindshieldMID = CreateSafeMID(TargetMesh, WindshieldGlassSlotIndex);

ApplyPaintConfig(PaintConfig);

if (WindshieldMID)
{
WindshieldMID->SetScalarParameterValue(FName("WindowTint"), WindowTint);
}
}

void UApexVehicleMaterialComponent::ApplyPaintConfig(const FApexCarPaintConfig& NewConfig)
{
PaintConfig = NewConfig;

if (PaintMID)
{
PaintMID->SetVectorParameterValue(FName("BaseColor"), PaintConfig.BaseColor);
PaintMID->SetScalarParameterValue(FName("Metallic"), PaintConfig.Metallic);
PaintMID->SetScalarParameterValue(FName("Roughness"), PaintConfig.Roughness);
PaintMID->SetScalarParameterValue(FName("ClearCoat"), PaintConfig.ClearCoat);
PaintMID->SetScalarParameterValue(FName("ClearCoatRoughness"), PaintConfig.ClearCoatRoughness);
PaintMID->SetScalarParameterValue(FName("FlakeIntensity"), PaintConfig.FlakeIntensity);
}
}

void UApexVehicleMaterialComponent::ApplyPaintPreset(EApexCarPaintFinish Finish, FLinearColor Color)
{
FApexCarPaintConfig Preset;
Preset.BaseColor = Color;

switch (Finish)
{
case EApexCarPaintFinish::Metallic:
Preset.Metallic = 0.88f;
Preset.Roughness = 0.22f;
Preset.ClearCoat = 1.0f;
Preset.ClearCoatRoughness = 0.04f;
Preset.FlakeIntensity = 0.35f;
break;

case EApexCarPaintFinish::Pearl:
Preset.Metallic = 0.65f;
Preset.Roughness = 0.18f;
Preset.ClearCoat = 1.0f;
Preset.ClearCoatRoughness = 0.03f;
Preset.FlakeIntensity = 0.55f;
break;

case EApexCarPaintFinish::Satin:
Preset.Metallic = 0.78f;
Preset.Roughness = 0.36f;
Preset.ClearCoat = 0.25f;
Preset.ClearCoatRoughness = 0.28f;
Preset.FlakeIntensity = 0.20f;
break;

case EApexCarPaintFinish::SolidGloss:
Preset.Metallic = 0.05f;
Preset.Roughness = 0.16f;
Preset.ClearCoat = 1.0f;
Preset.ClearCoatRoughness = 0.035f;
Preset.FlakeIntensity = 0.0f;
break;
}

ApplyPaintConfig(Preset);
}

void UApexVehicleMaterialComponent::SetWindshieldRainParams(float DropletDensity, float RainFlowSpeed)
{
if (WindshieldMID)
{
WindshieldMID->SetScalarParameterValue(FName("DropletDensity"), FMath::Clamp(DropletDensity, 0.0f, 1.0f));
WindshieldMID->SetScalarParameterValue(FName("RainFlowSpeed"), FMath::Max(RainFlowSpeed, 0.0f));
}
}

void UApexVehicleMaterialComponent::HandleTelemetryUpdated(const FApexVehicleTelemetry& Telemetry)
{
const UWorld* World = GetWorld();
if (!World)
{
return;
}

const float Now = World->GetTimeSeconds();
const float Dt = (LastTelemetryTime < 0.0f) ? 0.0f : FMath::Clamp(Now - LastTelemetryTime, 0.0f, 0.25f);
LastTelemetryTime = Now;

if (PaintMID)
{
PaintMID->SetScalarParameterValue(FName("Wetness"), Telemetry.RoadWetness);
}

if (HeadlightMID)
{
const float HeadEmissive = Telemetry.bHeadlightsOn
? (Telemetry.bHighBeamsOn ? HighBeamEmissive : LowBeamEmissive)
: 0.0f;
HeadlightMID->SetScalarParameterValue(FName("EmissiveIntensity"), HeadEmissive);
}

if (BrakeLightMID)
{
BrakeLightMID->SetScalarParameterValue(
FName("EmissiveIntensity"),
Telemetry.bBrakeLightsOn ? BrakeLightEmissive : (Telemetry.bHeadlightsOn ? 2.5f : 0.0f));
}

const bool bLeftOn = Telemetry.bTurnSignalBlinkOn &&
(Telemetry.TurnSignal == EApexTurnSignal::Left || Telemetry.TurnSignal == EApexTurnSignal::Hazard);
const bool bRightOn = Telemetry.bTurnSignalBlinkOn &&
(Telemetry.TurnSignal == EApexTurnSignal::Right || Telemetry.TurnSignal == EApexTurnSignal::Hazard);

if (TurnLeftMID)
{
TurnLeftMID->SetScalarParameterValue(FName("EmissiveIntensity"), bLeftOn ? TurnSignalEmissive : 0.0f);
}
if (TurnRightMID)
{
TurnRightMID->SetScalarParameterValue(FName("EmissiveIntensity"), bRightOn ? TurnSignalEmissive : 0.0f);
}

// Brake disc heat buildup / cooling (0..1)
const float SpeedFactor = FMath::Clamp(Telemetry.SpeedKmh / 180.0f, 0.0f, 1.0f);
const float HeatRate = Telemetry.BrakeInput * SpeedFactor * 0.85f;
const float CoolRate = FMath::Lerp(0.08f, 0.22f, SpeedFactor);
BrakeTemp01 = FMath::Clamp(BrakeTemp01 + (HeatRate - CoolRate) * Dt, 0.0f, 1.0f);

if (BrakeDiscMID)
{
BrakeDiscMID->SetScalarParameterValue(FName("DiscHeat"), BrakeTemp01);
}

if (WindshieldMID)
{
WindshieldMID->SetScalarParameterValue(FName("Wetness"), Telemetry.RoadWetness);
WindshieldMID->SetScalarParameterValue(FName("WiperAngleDeg"), Telemetry.WiperAngleDeg);
}
}