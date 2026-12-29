#include "World/ApexFoliageClusterActor.h"
#include "World/ApexWorldManagerSubsystem.h"
#include "Components/BoxComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

AApexFoliageClusterActor::AApexFoliageClusterActor()
{
PrimaryActorTick.bCanEverTick = false;

ScatterBounds = CreateDefaultSubobject<UBoxComponent>(TEXT("ScatterBounds"));
SetRootComponent(ScatterBounds);
ScatterBounds->SetMobility(EComponentMobility::Static);
ScatterBounds->SetBoxExtent(FVector(5000.0f, 5000.0f, 2000.0f));
ScatterBounds->SetCollisionEnabled(ECollisionEnabled::NoCollision);

FoliageHISM = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(TEXT("FoliageHISM"));
FoliageHISM->SetupAttachment(ScatterBounds);
FoliageHISM->SetMobility(EComponentMobility::Static);
FoliageHISM->SetCullDistances(StartCullDistance, EndCullDistance);
}

void AApexFoliageClusterActor::BeginPlay()
{
Super::BeginPlay();

if (const UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
const float Scale = WorldMgr->GetRecommendedCullDistanceScale();
FoliageHISM->SetCullDistances(FMath::RoundToInt(StartCullDistance * Scale), FMath::RoundToInt(EndCullDistance * Scale));
}
}

void AApexFoliageClusterActor::ClearInstances()
{
if (FoliageHISM)
{
FoliageHISM->ClearInstances();
}
}

void AApexFoliageClusterActor::RegenerateInstances()
{
ClearInstances();

UWorld* World = GetWorld();
if (!World || !FoliageMesh || !ScatterBounds || !FoliageHISM)
{
return;
}

FoliageHISM->SetStaticMesh(FoliageMesh);
FoliageHISM->SetCollisionEnabled(bEnableCollision ? ECollisionEnabled::QueryAndPhysics : ECollisionEnabled::NoCollision);
FoliageHISM->SetCastShadow(bCastShadows);
FoliageHISM->SetCullDistances(StartCullDistance, EndCullDistance);

FRandomStream Rng(RandomSeed);
const FVector Extent = ScatterBounds->GetUnscaledBoxExtent();
const FTransform ActorTransform = GetActorTransform();

FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(ApexFoliageScatter), true, this);
QueryParams.bReturnPhysicalMaterial = true;

int32 Placed = 0;
const int32 MaxAttempts = TargetInstanceCount * 4;

for (int32 Attempt = 0; Attempt < MaxAttempts && Placed < TargetInstanceCount; ++Attempt)
{
const float LocalX = Rng.FRandRange(-Extent.X, Extent.X);
const float LocalY = Rng.FRandRange(-Extent.Y, Extent.Y);

const FVector TraceStart = ActorTransform.TransformPosition(FVector(LocalX, LocalY, Extent.Z));
const FVector TraceEnd = ActorTransform.TransformPosition(FVector(LocalX, LocalY, -Extent.Z));

FHitResult Hit;
if (!World->LineTraceSingleByChannel(Hit, TraceStart, TraceEnd, ECC_WorldStatic, QueryParams) || !Hit.bBlockingHit)
{
continue;
}

// Avoid placing trees/rocks on roads
if (const AActor* HitActor = Hit.GetActor())
{
if (HitActor->ActorHasTag(FName("ApexRoad")))
{
continue;
}
}

if (const UPhysicalMaterial* PhysMat = Hit.PhysMaterial.Get())
{
const FString MatName = PhysMat->GetName().ToLower();
if (MatName.Contains(TEXT("asphalt")) || MatName.Contains(TEXT("cobble")) || MatName.Contains(TEXT("puddle")) || MatName.Contains(TEXT("water")))
{
continue;
}
}

const float CosSlope = FMath::Clamp(FVector::DotProduct(Hit.ImpactNormal, FVector::UpVector), -1.0f, 1.0f);
const float SlopeDeg = FMath::RadiansToDegrees(FMath::Acos(CosSlope));
if (SlopeDeg > MaxSlopeAngleDeg)
{
continue;
}

const float Yaw = Rng.FRandRange(0.0f, 360.0f);
const FQuat YawQuat(FVector::UpVector, FMath::DegreesToRadians(Yaw));
FQuat FinalQuat = YawQuat;

if (bAlignToSurfaceNormal)
{
const FQuat AlignQuat = FQuat::FindBetweenNormals(FVector::UpVector, Hit.ImpactNormal);
FinalQuat = FQuat::Slerp(FQuat::Identity, AlignQuat, NormalAlignStrength) * YawQuat;
}

const float UniformScale = Rng.FRandRange(FMath::Min(MinScale, MaxScale), FMath::Max(MinScale, MaxScale));
const FVector SpawnLoc = Hit.ImpactPoint - FVector(0.0f, 0.0f, VerticalSinkCm);

FoliageHISM->AddInstance(FTransform(FinalQuat, SpawnLoc, FVector(UniformScale)), true);
++Placed;
}
}