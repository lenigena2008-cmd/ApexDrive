#include "Visual/ApexVisualDirectorActor.h"
#include "World/ApexWorldManagerSubsystem.h"
#include "World/ApexRoadSplineActor.h"
#include "Core/ApexGameUserSettings.h"
#include "Graphics/ApexGraphicsTypes.h"
#include "Components/SceneComponent.h"
#include "Components/PostProcessComponent.h"
#include "Components/SpotLightComponent.h"
#include "Materials/MaterialParameterCollection.h"
#include "Materials/MaterialParameterCollectionInstance.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Pawn.h"
#include "Engine/World.h"

AApexVisualDirectorActor::AApexVisualDirectorActor()
{
PrimaryActorTick.bCanEverTick = false;

SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
SetRootComponent(SceneRoot);

GlobalPostProcess = CreateDefaultSubobject<UPostProcessComponent>(TEXT("GlobalPostProcess"));
GlobalPostProcess->SetupAttachment(SceneRoot);
GlobalPostProcess->bUnbound = true;
GlobalPostProcess->Priority = 10.0f;

ConfigurePhotorealisticPostProcess();
}

void AApexVisualDirectorActor::OnConstruction(const FTransform& Transform)
{
Super::OnConstruction(Transform);
ConfigurePhotorealisticPostProcess();
PushMPCParameters();
}

void AApexVisualDirectorActor::BeginPlay()
{
Super::BeginPlay();

ConfigurePhotorealisticPostProcess();
PushMPCParameters();

if (bEnablePooledStreetlights)
{
InitializeStreetlightPool();
UpdateStreetlightPool();
GetWorldTimerManager().SetTimer(
StreetlightUpdateTimerHandle,
this,
&AApexVisualDirectorActor::UpdateStreetlightPool,
StreetlightUpdateInterval,
true);
}
}

void AApexVisualDirectorActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
GetWorldTimerManager().ClearTimer(StreetlightUpdateTimerHandle);
Super::EndPlay(EndPlayReason);
}

void AApexVisualDirectorActor::ConfigurePhotorealisticPostProcess()
{
if (!GlobalPostProcess)
{
return;
}

FPostProcessSettings& S = GlobalPostProcess->Settings;

// Neutral EV100 auto-exposure tuned for European daylight + dark tunnels/night
S.bOverride_AutoExposureMethod = true;
S.AutoExposureMethod = EAutoExposureMethod::AEM_Histogram;
S.bOverride_AutoExposureMinBrightness = true;
S.AutoExposureMinBrightness = -4.0f;
S.bOverride_AutoExposureMaxBrightness = true;
S.AutoExposureMaxBrightness = 15.0f;
S.bOverride_AutoExposureBias = true;
S.AutoExposureBias = 0.0f;
S.bOverride_AutoExposureSpeedUp = true;
S.AutoExposureSpeedUp = 2.5f;
S.bOverride_AutoExposureSpeedDown = true;
S.AutoExposureSpeedDown = 1.8f;

// Restrained natural bloom & zero artificial lens artifacts
S.bOverride_BloomIntensity = true;
S.BloomIntensity = 0.25f;
S.bOverride_BloomThreshold = true;
S.BloomThreshold = 1.5f;
S.bOverride_VignetteIntensity = true;
S.VignetteIntensity = 0.12f;
S.bOverride_SceneFringeIntensity = true;
S.SceneFringeIntensity = 0.0f;
S.bOverride_LensFlareIntensity = true;
S.LensFlareIntensity = 0.0f;
S.bOverride_MotionBlurAmount = true;
S.MotionBlurAmount = 0.0f;

// Subtle filmic neutrality
S.bOverride_ColorSaturation = true;
S.ColorSaturation = FVector4(0.96f, 0.96f, 0.96f, 1.0f);
S.bOverride_ColorContrast = true;
S.ColorContrast = FVector4(1.03f, 1.03f, 1.03f, 1.0f);
}

void AApexVisualDirectorActor::ApplyEnvironmentVisualParams(const FApexEnvironmentVisualParams& NewParams)
{
CurrentParams = NewParams;
PushMPCParameters();
}

void AApexVisualDirectorActor::SetRoadWetnessVisuals(float Wetness01)
{
const float W = FMath::Clamp(Wetness01, 0.0f, 1.0f);
CurrentParams.RoadWetness = W;
CurrentParams.PuddleCoverage = FMath::Clamp((W - 0.25f) / 0.75f, 0.0f, 1.0f);
CurrentParams.AsphaltDarkening = FMath::Lerp(0.0f, 0.65f, W);
CurrentParams.RainRippleStrength = FMath::Clamp(W * 0.9f, 0.0f, 1.0f);
PushMPCParameters();
}

void AApexVisualDirectorActor::SetNightFactor(float NewNightFactor01)
{
const float N = FMath::Clamp(NewNightFactor01, 0.0f, 1.0f);
CurrentParams.NightFactor = N;
CurrentParams.StreetlightEmissive = N * 22.0f;
PushMPCParameters();
}

void AApexVisualDirectorActor::PushMPCParameters()
{
UWorld* World = GetWorld();
if (!World || !EnvironmentMPC)
{
return;
}

if (UMaterialParameterCollectionInstance* MPCInst = World->GetParameterCollectionInstance(EnvironmentMPC))
{
MPCInst->SetScalarParameterValue(FName("RoadWetness"), CurrentParams.RoadWetness);
MPCInst->SetScalarParameterValue(FName("PuddleCoverage"), CurrentParams.PuddleCoverage);
MPCInst->SetScalarParameterValue(FName("AsphaltDarkening"), CurrentParams.AsphaltDarkening);
MPCInst->SetScalarParameterValue(FName("RainRippleStrength"), CurrentParams.RainRippleStrength);
MPCInst->SetScalarParameterValue(FName("NightFactor"), CurrentParams.NightFactor);
MPCInst->SetScalarParameterValue(FName("StreetlightEmissive"), CurrentParams.StreetlightEmissive);
}
}

int32 AApexVisualDirectorActor::ResolveActiveStreetlightBudget() const
{
if (!bAutoScaleStreetlightsWithPreset)
{
return MaxActiveStreetlights;
}

if (const UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
switch (Settings->GetGraphicsPreset())
{
case EApexGraphicsPreset::Performance:
return FMath::Min(MaxActiveStreetlights, 6);
case EApexGraphicsPreset::ExtremeQuality:
return FMath::Max(MaxActiveStreetlights, 20);
case EApexGraphicsPreset::UltraRealistic:
default:
return MaxActiveStreetlights;
}
}
return MaxActiveStreetlights;
}

void AApexVisualDirectorActor::InitializeStreetlightPool()
{
for (USpotLightComponent* Light : StreetlightPool)
{
if (IsValid(Light))
{
Light->DestroyComponent();
}
}
StreetlightPool.Empty();

const int32 PoolSize = FMath::Max(MaxActiveStreetlights, 20);
for (int32 i = 0; i < PoolSize; ++i)
{
USpotLightComponent* Light = NewObject<USpotLightComponent>(this);
if (!Light)
{
continue;
}

Light->SetupAttachment(SceneRoot);
Light->SetMobility(EComponentMobility::Movable);
Light->IntensityUnits = ELightUnits::Lumens;
Light->SetCastShadows(false); // Preserves VSM physical pages on 8 GB VRAM
Light->SetInnerConeAngle(32.0f);
Light->SetOuterConeAngle(68.0f);
Light->SetAttenuationRadius(1600.0f);
Light->SetLightColor(StreetlightColor);
Light->SetVisibility(false);
Light->RegisterComponent();

StreetlightPool.Add(Light);
}
}

void AApexVisualDirectorActor::UpdateStreetlightPool()
{
if (StreetlightPool.Num() == 0)
{
return;
}

// Turn off lights cleanly during bright daylight
if (CurrentParams.NightFactor <= 0.05f)
{
for (USpotLightComponent* Light : StreetlightPool)
{
if (Light && Light->IsVisible())
{
Light->SetVisibility(false);
}
}
return;
}

const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
const UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this);
if (!PlayerPawn || !WorldMgr)
{
return;
}

const FVector PlayerLoc = PlayerPawn->GetActorLocation();
const float MaxDistSq = FMath::Square(StreetlightMaxDistanceCm);

TArray<TPair<float, FVector>> Candidates;
const TArray<AApexRoadSplineActor*> Roads = WorldMgr->GetRegisteredRoads();

for (const AApexRoadSplineActor* Road : Roads)
{
if (!Road)
{
continue;
}
for (const FTransform& T : Road->GetStreetlightWorldTransforms())
{
const FVector BulbPos = T.GetLocation() + FVector(0.0f, 0.0f, StreetlightBulbHeightCm);
const float DistSq = FVector::DistSquared(PlayerLoc, BulbPos);
if (DistSq <= MaxDistSq)
{
Candidates.Emplace(DistSq, BulbPos);
}
}
}

Candidates.Sort([](const TPair<float, FVector>& A, const TPair<float, FVector>& B)
{
return A.Key < B.Key;
});

const int32 ActiveBudget = FMath::Min(ResolveActiveStreetlightBudget(), StreetlightPool.Num());
const float TargetLumens = StreetlightPeakLumens * CurrentParams.NightFactor;

for (int32 i = 0; i < StreetlightPool.Num(); ++i)
{
USpotLightComponent* Light = StreetlightPool[i];
if (!Light)
{
continue;
}

if (i < ActiveBudget && i < Candidates.Num())
{
Light->SetWorldLocationAndRotation(Candidates[i].Value, FRotator(-90.0f, 0.0f, 0.0f));
Light->SetIntensity(TargetLumens);
Light->SetLightColor(StreetlightColor);
if (!Light->IsVisible())
{
Light->SetVisibility(true);
}
}
else if (Light->IsVisible())
{
Light->SetVisibility(false);
}
}
}