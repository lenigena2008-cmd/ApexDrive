#include "World/ApexWorldManagerSubsystem.h"
#include "World/ApexRoadSplineActor.h"
#include "Core/ApexGameUserSettings.h"
#include "Graphics/ApexGraphicsTypes.h"
#include "Engine/Engine.h"
#include "Engine/World.h"

UApexWorldManagerSubsystem* UApexWorldManagerSubsystem::Get(const UObject* WorldContextObject)
{
if (!WorldContextObject || !GEngine)
{
return nullptr;
}

if (UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::ReturnNull))
{
return World->GetSubsystem<UApexWorldManagerSubsystem>();
}
return nullptr;
}

void UApexWorldManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
Super::Initialize(Collection);
CurrentSector = FApexSectorDescriptor();
bPlayerInTunnel = false;
TunnelOverlapCount = 0;
}

void UApexWorldManagerSubsystem::Deinitialize()
{
RegisteredRoads.Empty();
Super::Deinitialize();
}

void UApexWorldManagerSubsystem::SetActiveSector(const FApexSectorDescriptor& NewSector)
{
const bool bChanged =
NewSector.SectorType != CurrentSector.SectorType ||
!NewSector.SectorDisplayName.EqualTo(CurrentSector.SectorDisplayName) ||
!FMath::IsNearlyEqual(NewSector.SpeedLimitKmh, CurrentSector.SpeedLimitKmh);

CurrentSector = NewSector;
if (bChanged)
{
OnSectorChanged.Broadcast(CurrentSector);
}
}

void UApexWorldManagerSubsystem::SetPlayerInTunnel(bool bInTunnel)
{
if (bInTunnel)
{
++TunnelOverlapCount;
}
else
{
TunnelOverlapCount = FMath::Max(0, TunnelOverlapCount - 1);
}

const bool bNewState = (TunnelOverlapCount > 0);
if (bNewState != bPlayerInTunnel)
{
bPlayerInTunnel = bNewState;
OnTunnelStateChanged.Broadcast(bPlayerInTunnel);
}
}

float UApexWorldManagerSubsystem::GetRecommendedCullDistanceScale() const
{
if (const UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
switch (Settings->GetGraphicsPreset())
{
case EApexGraphicsPreset::Performance:
return 0.75f;
case EApexGraphicsPreset::ExtremeQuality:
return 1.35f;
case EApexGraphicsPreset::UltraRealistic:
default:
return 1.0f;
}
}
return 1.0f;
}

void UApexWorldManagerSubsystem::RegisterRoadActor(AApexRoadSplineActor* RoadActor)
{
if (RoadActor)
{
RegisteredRoads.AddUnique(RoadActor);
}
}

void UApexWorldManagerSubsystem::UnregisterRoadActor(AApexRoadSplineActor* RoadActor)
{
RegisteredRoads.RemoveAll([RoadActor](const TWeakObjectPtr<AApexRoadSplineActor>& Entry)
{
return !Entry.IsValid() || Entry.Get() == RoadActor;
});
}

TArray<AApexRoadSplineActor*> UApexWorldManagerSubsystem::GetRegisteredRoads() const
{
TArray<AApexRoadSplineActor*> Result;
for (const TWeakObjectPtr<AApexRoadSplineActor>& Entry : RegisteredRoads)
{
if (Entry.IsValid())
{
Result.Add(Entry.Get());
}
}
return Result;
}