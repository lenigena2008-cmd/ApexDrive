#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Vehicle/ApexVehicleTypes.h"
#include "ApexVehicleWeatherEffectsComponent.generated.h"

class UNiagaraSystem;
class UNiagaraComponent;
class AApexSportsCarPawn;
class UApexVehicleMaterialComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnApexWindshieldRainUpdated, float, DropletDensity, float, RainFlowSpeed, float, WiperAngleDeg);

UCLASS(ClassGroup = (Apex), meta = (BlueprintSpawnableComponent))
class APEXDRIVE_API UApexVehicleWeatherEffectsComponent : public UActorComponent
{
GENERATED_BODY()

public:
UApexVehicleWeatherEffectsComponent();

virtual void BeginPlay() override;
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

UFUNCTION(BlueprintPure, Category = "Apex|Weather")
float GetGlassDropletDensity() const { return GlassDropletDensity; }

UFUNCTION(BlueprintPure, Category = "Apex|Weather")
float GetRainFlowSpeed() const { return RainFlowSpeed; }

UPROPERTY(BlueprintAssignable, Category = "Apex|Weather")
FOnApexWindshieldRainUpdated OnWindshieldRainUpdated;

protected:
UFUNCTION()
void HandleTelemetryUpdated(const FApexVehicleTelemetry& Telemetry);

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Niagara")
TObjectPtr<UNiagaraSystem> WheelSpraySystem;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Niagara")
TObjectPtr<UNiagaraSystem> PuddleSplashSystem;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Tuning")
float MinSpraySpeedKmh = 20.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Tuning")
float MinSplashSpeedKmh = 15.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Tuning")
float PuddleSplashCooldownSec = 0.25f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Windshield")
float DropletAccumulateRate = 0.28f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Windshield")
float WiperClearStrength = 0.72f;

private:
void EnsureWheelSprayPool(AActor* OwnerActor);
void UpdateWheelEffects(AApexSportsCarPawn* OwnerCar, const FApexVehicleTelemetry& Telemetry, float Now);
void UpdateWindshieldDroplets(const FApexVehicleTelemetry& Telemetry, float DeltaSeconds);

UPROPERTY(Transient)
TArray<TObjectPtr<UNiagaraComponent>> WheelSprayComponents;

UPROPERTY(Transient)
TWeakObjectPtr<UApexVehicleMaterialComponent> CachedMaterialComp;

TArray<float> LastSplashTimePerWheel;
float LastUpdateTime = -1.0f;
float GlassDropletDensity = 0.0f;
float RainFlowSpeed = 0.0f;
};