#include "Traffic/ApexTrafficManagerActor.h"
#include "Traffic/ApexTrafficVehicleActor.h"
#include "Traffic/ApexTrafficLightActor.h"
#include "World/ApexWorldManagerSubsystem.h"
#include "World/ApexRoadSplineActor.h"
#include "Weather/ApexWeatherDirectorActor.h"
#include "Core/ApexGameUserSettings.h"
#include "Components/SplineComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"

AApexTrafficManagerActor::AApexTrafficManagerActor()
{
PrimaryActorTick.bCanEverTick = false;
Rng.Initialize(2026);
}

void AApexTrafficManagerActor::BeginPlay()
{
Super::BeginPlay();

ActiveDensity = DefaultDensity;
ApplyDensityFromSettings();
RefreshTrafficLightsCache();
InitializePool();

GetWorldTimerManager().SetTimer(
DirectorTimerHandle,
this,
&AApexTrafficManagerActor::UpdateTrafficDirector,
ManagerUpdateIntervalSec,
true);
}

void AApexTrafficManagerActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
GetWorldTimerManager().ClearTimer(DirectorTimerHandle);
Super::EndPlay(EndPlayReason);
}

void AApexTrafficManagerActor::ApplyDensityFromSettings()
{
if (const UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
SetTrafficDensity(Settings->GetTrafficDensity());
}
}

void AApexTrafficManagerActor::SetTrafficDensity(EApexTrafficDensity NewDensity)
{
ActiveDensity = NewDensity;
const int32 TargetCount = GetTargetVehicleCount();

int32 Active = 0;
for (AApexTrafficVehicleActor* Car : VehiclePool)
{
if (Car && Car->IsActiveInWorld())
{
if (Active >= TargetCount)
{
Car->DeactivateToPool();
}
else
{
++Active;
}
}
}
}

int32 AApexTrafficManagerActor::GetTargetVehicleCount() const
{
switch (ActiveDensity)
{
case EApexTrafficDensity::Off:    return 0;
case EApexTrafficDensity::Low:    return FMath::Min(6, VehiclePool.Num());
case EApexTrafficDensity::Medium: return FMath::Min(12, VehiclePool.Num());
case EApexTrafficDensity::High:   return FMath::Min(20, VehiclePool.Num());
default:                          return 0;
}
}

int32 AApexTrafficManagerActor::GetActiveVehicleCount() const
{
int32 Count = 0;
for (const AApexTrafficVehicleActor* Car : VehiclePool)
{
if (Car && Car->IsActiveInWorld())
{
++Count;
}
}
return Count;
}

void AApexTrafficManagerActor::InitializePool()
{
UWorld* World = GetWorld();
if (!World || TrafficVehicleClasses.Num() == 0)
{
return;
}

FActorSpawnParameters SpawnParams;
SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

for (int32 i = 0; i < MaxPoolSize; ++i)
{
TSubclassOf<AApexTrafficVehicleActor> CarClass = TrafficVehicleClasses[i % TrafficVehicleClasses.Num()];
if (!CarClass)
{
continue;
}

if (AApexTrafficVehicleActor* Spawned = World->SpawnActor<AApexTrafficVehicleActor>(CarClass, FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams))
{
Spawned->SetCachedTrafficLights(&CachedLights);
Spawned->DeactivateToPool();
VehiclePool.Add(Spawned);
}
}
}

void AApexTrafficManagerActor::RefreshTrafficLightsCache()
{
CachedLights.Reset();
TArray<AActor*> FoundLights;
UGameplayStatics::GetAllActorsOfClass(this, AApexTrafficLightActor::StaticClass(), FoundLights);
for (AActor* Actor : FoundLights)
{
if (AApexTrafficLightActor* Light = Cast<AApexTrafficLightActor>(Actor))
{
CachedLights.Add(Light);
}
}
}

void AApexTrafficManagerActor::UpdateTrafficDirector()
{
LightsRefreshTimer += ManagerUpdateIntervalSec;
if (LightsRefreshTimer >= 3.0f)
{
LightsRefreshTimer = 0.0f;
RefreshTrafficLightsCache();
}

const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
const UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this);
if (!PlayerPawn || !WorldMgr)
{
return;
}

bool bHeadlightsOn = false;
if (const AApexWeatherDirectorActor* WeatherDir = Cast<AApexWeatherDirectorActor>(UGameplayStatics::GetActorOfClass(this, AApexWeatherDirectorActor::StaticClass())))
{
bHeadlightsOn = WeatherDir->IsHeadlightsRecommended();
}

const FVector PlayerLoc = PlayerPawn->GetActorLocation();
const float DespawnDistSq = FMath::Square(DespawnDistanceCm);

int32 ActiveCount = 0;
for (AApexTrafficVehicleActor* Car : VehiclePool)
{
if (!Car || !Car->IsActiveInWorld())
{
continue;
}

Car->SetNightHeadlights(bHeadlightsOn);

if (FVector::DistSquared(Car->GetActorLocation(), PlayerLoc) > DespawnDistSq)
{
Car->DeactivateToPool();
}
else
{
++ActiveCount;
}
}

const int32 TargetCount = GetTargetVehicleCount();
if (ActiveCount >= TargetCount)
{
return;
}

const TArray<AApexRoadSplineActor*> Roads = WorldMgr->GetRegisteredRoads();
if (Roads.Num() == 0)
{
return;
}

// Spawn at most 2 vehicles per director tick to prevent frame spikes on Ryzen 5 5600
int32 SpawnedThisTick = 0;
for (AApexTrafficVehicleActor* Car : VehiclePool)
{
if (ActiveCount >= TargetCount || SpawnedThisTick >= 2)
{
break;
}
if (!Car || Car->IsActiveInWorld())
{
continue;
}

AApexRoadSplineActor* Road = Roads[Rng.RandRange(0, Roads.Num() - 1)];
if (!Road || !Road->GetRoadSpline() || Road->GetRoadSpline()->GetSplineLength() < 2500.0f)
{
continue;
}

const USplineComponent* Spline = Road->GetRoadSpline();
const float Dist = Rng.FRandRange(200.0f, Spline->GetSplineLength() - 200.0f);
const FVector CandidatePos = Spline->GetLocationAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
const float DistToPlayer = FVector::Dist(CandidatePos, PlayerLoc);

if (DistToPlayer < MinSpawnDistanceCm || DistToPlayer > MaxSpawnDistanceCm)
{
continue;
}

bool bTooClose = false;
for (const AApexTrafficVehicleActor* Other : VehiclePool)
{
if (Other && Other->IsActiveInWorld() && FVector::DistSquared(Other->GetActorLocation(), CandidatePos) < FMath::Square(2400.0f))
{
bTooClose = true;
break;
}
}
if (bTooClose)
{
continue;
}

const bool bForward = Rng.FRand() >= 0.5f;
Car->SetNightHeadlights(bHeadlightsOn);
Car->ActivateOnRoad(Road, Dist, LaneOffsetCm, bForward);
++ActiveCount;
++SpawnedThisTick;
}
}