#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Visual/ApexVisualTypes.h"
#include "Vehicle/ApexVehicleTypes.h"
#include "ApexVehicleMaterialComponent.generated.h"

class UMeshComponent;
class UMaterialInstanceDynamic;

UCLASS(ClassGroup = (Apex), meta = (BlueprintSpawnableComponent))
class APEXDRIVE_API UApexVehicleMaterialComponent : public UActorComponent
{
GENERATED_BODY()

public:
UApexVehicleMaterialComponent();

virtual void BeginPlay() override;

UFUNCTION(BlueprintCallable, Category = "Apex|Visual")
void InitializeMaterials(UMeshComponent* TargetMesh);

UFUNCTION(BlueprintCallable, Category = "Apex|Visual")
void ApplyPaintConfig(const FApexCarPaintConfig& NewConfig);

UFUNCTION(BlueprintCallable, Category = "Apex|Visual")
void ApplyPaintPreset(EApexCarPaintFinish Finish, FLinearColor Color);

UFUNCTION(BlueprintCallable, Category = "Apex|Visual")
void SetWindshieldRainParams(float DropletDensity, float RainFlowSpeed);

UFUNCTION(BlueprintPure, Category = "Apex|Visual")
const FApexCarPaintConfig& GetPaintConfig() const { return PaintConfig; }

UFUNCTION(BlueprintPure, Category = "Apex|Visual")
float GetBrakeDiscTemperature01() const { return BrakeTemp01; }

protected:
UFUNCTION()
void HandleTelemetryUpdated(const FApexVehicleTelemetry& Telemetry);

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Paint")
FApexCarPaintConfig PaintConfig;

// Set to -1 for any slot not yet mapped on your skeletal mesh
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Slots")
int32 PaintSlotIndex = 0;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Slots")
int32 HeadlightSlotIndex = -1;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Slots")
int32 BrakeLightSlotIndex = -1;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Slots")
int32 TurnLeftSlotIndex = -1;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Slots")
int32 TurnRightSlotIndex = -1;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Slots")
int32 BrakeDiscSlotIndex = -1;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Slots")
int32 WindshieldGlassSlotIndex = -1;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Intensity")
float LowBeamEmissive = 18.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Intensity")
float HighBeamEmissive = 45.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Intensity")
float BrakeLightEmissive = 24.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Intensity")
float TurnSignalEmissive = 16.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Glass", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float WindowTint = 0.28f;

private:
UMaterialInstanceDynamic* CreateSafeMID(UMeshComponent* Mesh, int32 SlotIndex) const;

UPROPERTY(Transient)
TObjectPtr<UMaterialInstanceDynamic> PaintMID;

UPROPERTY(Transient)
TObjectPtr<UMaterialInstanceDynamic> HeadlightMID;

UPROPERTY(Transient)
TObjectPtr<UMaterialInstanceDynamic> BrakeLightMID;

UPROPERTY(Transient)
TObjectPtr<UMaterialInstanceDynamic> TurnLeftMID;

UPROPERTY(Transient)
TObjectPtr<UMaterialInstanceDynamic> TurnRightMID;

UPROPERTY(Transient)
TObjectPtr<UMaterialInstanceDynamic> BrakeDiscMID;

UPROPERTY(Transient)
TObjectPtr<UMaterialInstanceDynamic> WindshieldMID;

float BrakeTemp01 = 0.0f;
float LastTelemetryTime = -1.0f;
};