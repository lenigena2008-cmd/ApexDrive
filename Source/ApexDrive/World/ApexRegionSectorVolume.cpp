#include "World/ApexRegionSectorVolume.h"
#include "World/ApexWorldManagerSubsystem.h"
#include "Components/BoxComponent.h"
#include "GameFramework/Pawn.h"

AApexRegionSectorVolume::AApexRegionSectorVolume()
{
PrimaryActorTick.bCanEverTick = false;

SectorBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("SectorBounds"));
SetRootComponent(SectorBounds);
SectorBounds->SetMobility(EComponentMobility::Static);
SectorBounds->SetBoxExtent(FVector(5000.0f, 5000.0f, 1500.0f));
SectorBounds->SetCollisionProfileName(TEXT("Trigger"));
SectorBounds->SetGenerateOverlapEvents(true);
}

void AApexRegionSectorVolume::BeginPlay()
{
Super::BeginPlay();

SectorBounds->OnComponentBeginOverlap.AddDynamic(this, &AApexRegionSectorVolume::OnSectorBeginOverlap);
SectorBounds->OnComponentEndOverlap.AddDynamic(this, &AApexRegionSectorVolume::OnSectorEndOverlap);
}

void AApexRegionSectorVolume::OnSectorBeginOverlap(
UPrimitiveComponent* OverlappedComponent,
AActor* OtherActor,
UPrimitiveComponent* OtherComp,
int32 OtherBodyIndex,
bool bFromSweep,
const FHitResult& SweepResult)
{
const APawn* Pawn = Cast<APawn>(OtherActor);
if (!Pawn || !Pawn->IsPlayerControlled())
{
return;
}

if (UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
if (SectorDescriptor.bIsTunnelZone)
{
WorldMgr->SetPlayerInTunnel(true);
}
else
{
WorldMgr->SetActiveSector(SectorDescriptor);
}
}
}

void AApexRegionSectorVolume::OnSectorEndOverlap(
UPrimitiveComponent* OverlappedComponent,
AActor* OtherActor,
UPrimitiveComponent* OtherComp,
int32 OtherBodyIndex)
{
const APawn* Pawn = Cast<APawn>(OtherActor);
if (!Pawn || !Pawn->IsPlayerControlled())
{
return;
}

if (SectorDescriptor.bIsTunnelZone)
{
if (UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
WorldMgr->SetPlayerInTunnel(false);
}
}
}