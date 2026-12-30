#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ApexTrafficVehicleActor.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UMaterialInstanceDynamic;
class AApexRoadSplineActor;
class AApexTrafficLightActor;

UCLASS()
class APEXDRIVE_API AApexTrafficVehicleActor : public AActor
{
GENERATED_BODY()

public:
AApexTrafficVehicleActor();

virtual void Tick(float DeltaSeconds) override;

void ActivateOnRoad(
AApexRoadSplineActor* RoadActor,
float StartDistanceCm,
float LaneOffsetCm,
bool bForwardDirection);

void DeactivateToPool();

void SetCachedTrafficLights(const TArray<TWeakObjectPtr<AApexTrafficLightActor>>* LightsPtr);
void SetNightHeadlights(bool bLightsOn);

UFUNCTION(BlueprintPure, Category = "Apex|Traffic")
bool IsActiveInWorld() const { return bIsActive; }

UFUNCTION(BlueprintPure, Category = "Apex|Traffic")
float GetCurrentSpeedMs() const { return CurrentSpeedMs; }

protected:
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Traffic")
TObjectPtr<USceneComponent> SceneRoot;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Traffic")
TObjectPtr<UStaticMeshComponent> BodyMesh;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|AI")
float MaxCruiseSpeedKmh = 95.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|AI")
float AccelerationMs2 = 2.8f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|AI")
float BrakingDecelMs2 = 6.8f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|AI")
float DetectionIntervalSec = 0.12f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Visual")
int32 LightMaterialSlotIndex = -1;

private:
void UpdateObstacleAndSignalCheck();
void SnapToRoadSurface(const FVector& BaseSplinePos, FVector& OutLocation, FRotator& OutRotation) const;
void UpdateLightMaterial(bool bBraking, bool bHeadlights);

TWeakObjectPtr<AApexRoadSplineActor> AssignedRoad;
const TArray<TWeakObjectPtr<AApexTrafficLightActor>>* CachedLights = nullptr;

bool bIsActive = false;
bool bMoveForward = true;
float DistanceAlongSplineCm = 0.0f;
float ActiveLaneOffsetCm = 175.0f;
float CurrentSpeedMs = 0.0f;
float TargetSpeedMs = 0.0f;
float ObstacleCheckTimer = 0.0f;
bool bMustStop = false;
bool bHeadlightsOn = false;
bool bLastBrakeLightState = false;
bool bLastHeadlightState = false;

UPROPERTY(Transient)
TObjectPtr<UMaterialInstanceDynamic> LightMID;
};