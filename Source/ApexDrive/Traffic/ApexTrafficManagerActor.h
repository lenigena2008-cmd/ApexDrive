#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "Traffic/ApexTrafficTypes.h"
#include "ApexTrafficManagerActor.generated.h"

class AApexTrafficVehicleActor;
class AApexTrafficLightActor;

UCLASS()
class APEXDRIVE_API AApexTrafficManagerActor : public AActor
{
GENERATED_BODY()

public:
AApexTrafficManagerActor();

virtual void BeginPlay() override;
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

UFUNCTION(BlueprintCallable, Category = "Apex|Traffic")
void SetTrafficDensity(EApexTrafficDensity NewDensity);

UFUNCTION(BlueprintCallable, Category = "Apex|Traffic")
void ApplyDensityFromSettings();

UFUNCTION(BlueprintPure, Category = "Apex|Traffic")
int32 GetActiveVehicleCount() const;

protected:
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Pool")
TArray<TSubclassOf<AApexTrafficVehicleActor>> TrafficVehicleClasses;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Pool")
EApexTrafficDensity DefaultDensity = EApexTrafficDensity::Medium;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Pool", meta = (ClampMin = "4", ClampMax = "30"))
int32 MaxPoolSize = 20;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Spawning")
float MinSpawnDistanceCm = 7000.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Spawning")
float MaxSpawnDistanceCm = 26000.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Spawning")
float DespawnDistanceCm = 34000.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Spawning")
float LaneOffsetCm = 175.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Spawning")
float ManagerUpdateIntervalSec = 1.0f;

private:
void InitializePool();
void UpdateTrafficDirector();
void RefreshTrafficLightsCache();
int32 GetTargetVehicleCount() const;

UPROPERTY(Transient)
TArray<TObjectPtr<AApexTrafficVehicleActor>> VehiclePool;

TArray<TWeakObjectPtr<AApexTrafficLightActor>> CachedLights;
EApexTrafficDensity ActiveDensity = EApexTrafficDensity::Medium;
FRandomStream Rng;
float LightsRefreshTimer = 0.0f;
FTimerHandle DirectorTimerHandle;
};