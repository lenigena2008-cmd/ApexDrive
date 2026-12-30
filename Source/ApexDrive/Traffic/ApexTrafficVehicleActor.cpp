#include "Traffic/ApexTrafficVehicleActor.h"
#include "Traffic/ApexTrafficLightActor.h"
#include "World/ApexRoadSplineActor.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SplineComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "CollisionQueryParams.h"
#include "Engine/World.h"

AApexTrafficVehicleActor::AApexTrafficVehicleActor()
{
PrimaryActorTick.bCanEverTick = true;
Tags.AddUnique(FName("ApexTraffic"));

SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
SetRootComponent(SceneRoot);

BodyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BodyMesh"));
BodyMesh->SetupAttachment(SceneRoot);
BodyMesh->SetMobility(EComponentMobility::Movable);
BodyMesh->SetSimulatePhysics(false);
BodyMesh->SetCollisionProfileName(TEXT("BlockAllDynamic"));

SetActorHiddenInGame(true);
SetActorEnableCollision(false);
SetActorTickEnabled(false);
}

void AApexTrafficVehicleActor::SetCachedTrafficLights(const TArray<TWeakObjectPtr<AApexTrafficLightActor>>* LightsPtr)
{
CachedLights = LightsPtr;
}

void AApexTrafficVehicleActor::SetNightHeadlights(bool bLightsOn)
{
bHeadlightsOn = bLightsOn;
}

void AApexTrafficVehicleActor::ActivateOnRoad(
AApexRoadSplineActor* RoadActor,
float StartDistanceCm,
float LaneOffsetCm,
bool bForwardDirection)
{
if (!RoadActor || !RoadActor->GetRoadSpline())
{
DeactivateToPool();
return;
}

AssignedRoad = RoadActor;
bMoveForward = bForwardDirection;
ActiveLaneOffsetCm = LaneOffsetCm;
DistanceAlongSplineCm = StartDistanceCm;

const float RoadLimitKmh = FMath::Min(RoadActor->GetSpeedLimitKmh(), MaxCruiseSpeedKmh);
TargetSpeedMs = (RoadLimitKmh * 0.92f) / 3.6f;
CurrentSpeedMs = TargetSpeedMs * 0.65f;
ObstacleCheckTimer = 0.0f;
bMustStop = false;

if (!LightMID && LightMaterialSlotIndex >= 0 && LightMaterialSlotIndex < BodyMesh->GetNumMaterials())
{
LightMID = BodyMesh->CreateDynamicMaterialInstance(LightMaterialSlotIndex);
}

bIsActive = true;
SetActorHiddenInGame(false);
SetActorEnableCollision(true);
SetActorTickEnabled(true);

const USplineComponent* Spline = RoadActor->GetRoadSpline();
const FVector SplinePos = Spline->GetLocationAtDistanceAlongSpline(DistanceAlongSplineCm, ESplineCoordinateSpace::World);
const FVector RightVec = Spline->GetRightVectorAtDistanceAlongSpline(DistanceAlongSplineCm, ESplineCoordinateSpace::World);
const FVector SpawnPos = SplinePos + RightVec * (bMoveForward ? ActiveLaneOffsetCm : -ActiveLaneOffsetCm);

FRotator SpawnRot = Spline->GetRotationAtDistanceAlongSpline(DistanceAlongSplineCm, ESplineCoordinateSpace::World);
if (!bMoveForward)
{
SpawnRot.Yaw += 180.0f;
}

FVector GroundPos = SpawnPos;
SnapToRoadSurface(SpawnPos, GroundPos, SpawnRot);
SetActorLocationAndRotation(GroundPos, SpawnRot, false, nullptr, ETeleportType::TeleportPhysics);
}

void AApexTrafficVehicleActor::DeactivateToPool()
{
bIsActive = false;
AssignedRoad = nullptr;
CurrentSpeedMs = 0.0f;
bMustStop = false;
SetActorHiddenInGame(true);
SetActorEnableCollision(false);
SetActorTickEnabled(false);
}

void AApexTrafficVehicleActor::Tick(float DeltaSeconds)
{
Super::Tick(DeltaSeconds);

if (!bIsActive)
{
return;
}

AApexRoadSplineActor* Road = AssignedRoad.Get();
if (!Road || !Road->GetRoadSpline())
{
DeactivateToPool();
return;
}

ObstacleCheckTimer -= DeltaSeconds;
if (ObstacleCheckTimer <= 0.0f)
{
ObstacleCheckTimer = DetectionIntervalSec;
UpdateObstacleAndSignalCheck();
}

const float DesiredSpeed = bMustStop ? 0.0f : TargetSpeedMs;
const float Rate = (DesiredSpeed < CurrentSpeedMs) ? BrakingDecelMs2 : AccelerationMs2;
const float PrevSpeed = CurrentSpeedMs;
CurrentSpeedMs = FMath::FInterpConstantTo(CurrentSpeedMs, DesiredSpeed, DeltaSeconds, Rate);

const bool bIsBraking = bMustStop || (CurrentSpeedMs < PrevSpeed - 0.1f * DeltaSeconds && PrevSpeed > 1.0f);
UpdateLightMaterial(bIsBraking, bHeadlightsOn);

USplineComponent* Spline = Road->GetRoadSpline();
const float SplineLen = Spline->GetSplineLength();
const float DeltaDistCm = (CurrentSpeedMs * 100.0f) * DeltaSeconds;

DistanceAlongSplineCm += bMoveForward ? DeltaDistCm : -DeltaDistCm;
if (Spline->IsClosedLoop())
{
DistanceAlongSplineCm = FMath::Fmod(DistanceAlongSplineCm + SplineLen, SplineLen);
}
else if (DistanceAlongSplineCm >= SplineLen || DistanceAlongSplineCm <= 0.0f)
{
DeactivateToPool();
return;
}

const FVector SplinePos = Spline->GetLocationAtDistanceAlongSpline(DistanceAlongSplineCm, ESplineCoordinateSpace::World);
const FVector RightVec = Spline->GetRightVectorAtDistanceAlongSpline(DistanceAlongSplineCm, ESplineCoordinateSpace::World);
const FVector DesiredPos = SplinePos + RightVec * (bMoveForward ? ActiveLaneOffsetCm : -ActiveLaneOffsetCm);

FRotator DesiredRot = Spline->GetRotationAtDistanceAlongSpline(DistanceAlongSplineCm, ESplineCoordinateSpace::World);
if (!bMoveForward)
{
DesiredRot.Yaw += 180.0f;
}

FVector FinalPos = DesiredPos;
SnapToRoadSurface(DesiredPos, FinalPos, DesiredRot);

const FRotator SmoothRot = FMath::RInterpTo(GetActorRotation(), DesiredRot, DeltaSeconds, 8.0f);
SetActorLocationAndRotation(FinalPos, SmoothRot);
}

void AApexTrafficVehicleActor::UpdateObstacleAndSignalCheck()
{
bMustStop = false;

UWorld* World = GetWorld();
if (!World)
{
return;
}

const FVector Forward = GetActorForwardVector();
const FVector TraceStart = GetActorLocation() + FVector(0.0f, 0.0f, 95.0f) + Forward * 235.0f;
const float LookAheadCm = FMath::Clamp(700.0f + CurrentSpeedMs * 95.0f, 700.0f, 2400.0f);
const FVector TraceEnd = TraceStart + Forward * LookAheadCm;

FCollisionQueryParams Params(SCENE_QUERY_STAT(ApexTrafficLookAhead), false, this);
FHitResult Hit;
if (World->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_Visibility, Params) && Hit.bBlockingHit)
{
if (Hit.GetActor())
{
bMustStop = true;
return;
}
}

// Check cached intersection lights (zero actor search per tick)
if (CachedLights)
{
const FVector MyLoc = GetActorLocation();
for (const TWeakObjectPtr<AApexTrafficLightActor>& WeakLight : *CachedLights)
{
const AApexTrafficLightActor* Light = WeakLight.Get();
if (!Light || Light->GetLightState() == EApexTrafficLightState::Green)
{
continue;
}

// Light actor +X faces approaching cars
if (FVector::DotProduct(Forward, Light->GetActorForwardVector()) > -0.35f)
{
continue;
}

const FVector ToLight = Light->GetActorLocation() - MyLoc;
const float ForwardDist = FVector::DotProduct(ToLight, Forward);
const float LateralDist = FMath::Abs(FVector::DotProduct(ToLight, GetActorRightVector()));
const float StopDist = Light->GetStopDistanceCm();

if (ForwardDist > 120.0f && ForwardDist < StopDist + 650.0f && LateralDist < 750.0f)
{
bMustStop = true;
return;
}
}
}
}

void AApexTrafficVehicleActor::SnapToRoadSurface(const FVector& BaseSplinePos, FVector& OutLocation, FRotator& OutRotation) const
{
UWorld* World = GetWorld();
if (!World)
{
OutLocation = BaseSplinePos;
return;
}

FCollisionQueryParams Params(SCENE_QUERY_STAT(ApexTrafficGround), false, this);
FHitResult Hit;
if (World->LineTraceSingleByChannel(
Hit,
BaseSplinePos + FVector(0.0f, 0.0f, 180.0f),
BaseSplinePos - FVector(0.0f, 0.0f, 220.0f),
ECC_WorldStatic,
Params) && Hit.bBlockingHit)
{
OutLocation = Hit.ImpactPoint;
}
else
{
OutLocation = BaseSplinePos;
}
}

void AApexTrafficVehicleActor::UpdateLightMaterial(bool bBraking, bool bHeadlights)
{
if (!LightMID)
{
return;
}

if (bBraking != bLastBrakeLightState)
{
bLastBrakeLightState = bBraking;
LightMID->SetScalarParameterValue(FName("BrakeEmissive"), bBraking ? 18.0f : (bHeadlights ? 2.0f : 0.0f));
}

if (bHeadlights != bLastHeadlightState)
{
bLastHeadlightState = bHeadlights;
LightMID->SetScalarParameterValue(FName("HeadlightEmissive"), bHeadlights ? 16.0f : 0.0f);
LightMID->SetScalarParameterValue(FName("BrakeEmissive"), bBraking ? 18.0f : (bHeadlights ? 2.0f : 0.0f));
}
}