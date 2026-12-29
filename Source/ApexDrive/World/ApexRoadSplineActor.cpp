#include "World/ApexRoadSplineActor.h"
#include "World/ApexWorldManagerSubsystem.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

AApexRoadSplineActor::AApexRoadSplineActor()
{
PrimaryActorTick.bCanEverTick = false;
Tags.AddUnique(FName("ApexRoad"));

RoadSpline = CreateDefaultSubobject<USplineComponent>(TEXT("RoadSpline"));
SetRootComponent(RoadSpline);
RoadSpline->SetMobility(EComponentMobility::Static);

GuardrailISM = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("GuardrailISM"));
GuardrailISM->SetupAttachment(RoadSpline);
GuardrailISM->SetMobility(EComponentMobility::Static);
GuardrailISM->SetCollisionProfileName(TEXT("BlockAll"));
GuardrailISM->SetCullDistances(PropStartCullDistance, PropEndCullDistance);

StreetlightISM = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("StreetlightISM"));
StreetlightISM->SetupAttachment(RoadSpline);
StreetlightISM->SetMobility(EComponentMobility::Static);
StreetlightISM->SetCollisionProfileName(TEXT("BlockAll"));
StreetlightISM->SetCullDistances(PropStartCullDistance, PropEndCullDistance);
}

void AApexRoadSplineActor::OnConstruction(const FTransform& Transform)
{
Super::OnConstruction(Transform);
RebuildRoad();
}

void AApexRoadSplineActor::BeginPlay()
{
Super::BeginPlay();

if (UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
WorldMgr->RegisterRoadActor(this);
const float Scale = WorldMgr->GetRecommendedCullDistanceScale();
GuardrailISM->SetCullDistances(FMath::RoundToInt(PropStartCullDistance * Scale), FMath::RoundToInt(PropEndCullDistance * Scale));
StreetlightISM->SetCullDistances(FMath::RoundToInt(PropStartCullDistance * Scale), FMath::RoundToInt(PropEndCullDistance * Scale));
}
}

void AApexRoadSplineActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
if (UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
WorldMgr->UnregisterRoadActor(this);
}
Super::EndPlay(EndPlayReason);
}

void AApexRoadSplineActor::ClearGeneratedSplineMeshes()
{
for (USplineMeshComponent* MeshComp : GeneratedSplineMeshes)
{
if (IsValid(MeshComp))
{
RemoveInstanceComponent(MeshComp);
MeshComp->DestroyComponent();
}
}
GeneratedSplineMeshes.Empty();
}

void AApexRoadSplineActor::RebuildRoad()
{
ClearGeneratedSplineMeshes();
GuardrailISM->ClearInstances();
StreetlightISM->ClearInstances();
StreetlightWorldTransforms.Reset();

if (!RoadSpline || IsTemplate())
{
return;
}

const float SplineLength = RoadSpline->GetSplineLength();
if (SplineLength < 50.0f)
{
return;
}

// Build road spline meshes
if (RoadSegmentMesh && SegmentLengthCm > 50.0f && GetWorld())
{
const int32 NumSegments = FMath::Max(1, FMath::CeilToInt(SplineLength / SegmentLengthCm));
const float ActualSegLen = SplineLength / static_cast<float>(NumSegments);

for (int32 i = 0; i < NumSegments; ++i)
{
const float StartDist = i * ActualSegLen;
const float EndDist = (i + 1) * ActualSegLen;

const FVector StartPos = RoadSpline->GetLocationAtDistanceAlongSpline(StartDist, ESplineCoordinateSpace::Local);
const FVector EndPos = RoadSpline->GetLocationAtDistanceAlongSpline(EndDist, ESplineCoordinateSpace::Local);
const FVector StartTangent = RoadSpline->GetDirectionAtDistanceAlongSpline(StartDist, ESplineCoordinateSpace::Local) * ActualSegLen;
const FVector EndTangent = RoadSpline->GetDirectionAtDistanceAlongSpline(EndDist, ESplineCoordinateSpace::Local) * ActualSegLen;
const FVector UpDir = RoadSpline->GetUpVectorAtDistanceAlongSpline((StartDist + EndDist) * 0.5f, ESplineCoordinateSpace::Local);

USplineMeshComponent* SplineMesh = NewObject<USplineMeshComponent>(this, USplineMeshComponent::StaticClass(), NAME_None, RF_Transactional);
if (!SplineMesh)
{
continue;
}

SplineMesh->SetMobility(EComponentMobility::Static);
SplineMesh->AttachToComponent(RoadSpline, FAttachmentTransformRules::KeepRelativeTransform);
SplineMesh->SetStaticMesh(RoadSegmentMesh);
if (RoadMaterialOverride)
{
SplineMesh->SetMaterial(0, RoadMaterialOverride);
}
SplineMesh->SetForwardAxis(ESplineMeshAxis::X, false);
SplineMesh->SetStartAndEnd(StartPos, StartTangent, EndPos, EndTangent, false);
SplineMesh->SetStartScale(RoadScale, false);
SplineMesh->SetEndScale(RoadScale, false);
SplineMesh->SetSplineUpDir(UpDir, false);
SplineMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
SplineMesh->SetCollisionProfileName(TEXT("BlockAll"));
SplineMesh->ComponentTags.AddUnique(FName("ApexRoad"));

if (RoadPhysicalMaterial)
{
SplineMesh->SetPhysMaterialOverride(RoadPhysicalMaterial);
}

SplineMesh->UpdateMesh();
AddInstanceComponent(SplineMesh);
SplineMesh->RegisterComponent();
GeneratedSplineMeshes.Add(SplineMesh);
}
}

// Build instanced guardrails
GuardrailISM->SetStaticMesh(GuardrailMesh);
GuardrailISM->SetCullDistances(PropStartCullDistance, PropEndCullDistance);
if (GuardrailMesh && (bGenerateLeftGuardrail || bGenerateRightGuardrail) && GuardrailSpacingCm > 50.0f)
{
for (float Dist = 0.0f; Dist < SplineLength; Dist += GuardrailSpacingCm)
{
const FVector Pos = RoadSpline->GetLocationAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::Local);
const FVector Right = RoadSpline->GetRightVectorAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::Local);
const FQuat BaseQuat = RoadSpline->GetRotationAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::Local).Quaternion();

if (bGenerateLeftGuardrail)
{
const FVector LeftPos = Pos - Right * GuardrailEdgeOffsetCm;
GuardrailISM->AddInstance(FTransform(BaseQuat, LeftPos), false);
}
if (bGenerateRightGuardrail)
{
const FVector RightPos = Pos + Right * GuardrailEdgeOffsetCm;
const FQuat FlippedQuat = BaseQuat * FQuat(FVector::UpVector, PI);
GuardrailISM->AddInstance(FTransform(FlippedQuat, RightPos), false);
}
}
}

// Build instanced streetlights + store world positions for pooled dynamic lights
StreetlightISM->SetStaticMesh(StreetlightMesh);
StreetlightISM->SetCullDistances(PropStartCullDistance, PropEndCullDistance);
if (StreetlightMesh && bGenerateStreetlights && StreetlightSpacingCm > 200.0f)
{
int32 LightIdx = 0;
for (float Dist = StreetlightSpacingCm * 0.5f; Dist < SplineLength; Dist += StreetlightSpacingCm)
{
const FVector WorldPos = RoadSpline->GetLocationAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
const FVector WorldRight = RoadSpline->GetRightVectorAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World);
const FQuat BaseWorldQuat = RoadSpline->GetRotationAtDistanceAlongSpline(Dist, ESplineCoordinateSpace::World).Quaternion();

const float SideSign = bAlternateStreetlightSides ? ((LightIdx % 2 == 0) ? -1.0f : 1.0f) : 1.0f;
const FVector LightPos = WorldPos + WorldRight * (SideSign * StreetlightEdgeOffsetCm);
const FQuat LightQuat = (SideSign < 0.0f) ? BaseWorldQuat : (BaseWorldQuat * FQuat(FVector::UpVector, PI));

const FTransform WorldTransform(LightQuat, LightPos);
StreetlightWorldTransforms.Add(WorldTransform);
StreetlightISM->AddInstance(WorldTransform, true);
++LightIdx;
}
}
}