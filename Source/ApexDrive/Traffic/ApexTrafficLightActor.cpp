#include "Traffic/ApexTrafficLightActor.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

AApexTrafficLightActor::AApexTrafficLightActor()
{
PrimaryActorTick.bCanEverTick = true;
PrimaryActorTick.TickInterval = 0.1f;

SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
SetRootComponent(SceneRoot);

SignalPoleMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("SignalPoleMesh"));
SignalPoleMesh->SetupAttachment(SceneRoot);
SignalPoleMesh->SetMobility(EComponentMobility::Static);
}

void AApexTrafficLightActor::BeginPlay()
{
Super::BeginPlay();

if (SignalEmissiveSlotIndex >= 0 && SignalEmissiveSlotIndex < SignalPoleMesh->GetNumMaterials())
{
SignalMID = SignalPoleMesh->CreateDynamicMaterialInstance(SignalEmissiveSlotIndex);
}

const float TotalCycle = FMath::Max(GreenDurationSec + YellowDurationSec + RedDurationSec, 1.0f);
PhaseTimer = FMath::Fmod(FMath::Max(InitialPhaseOffsetSec, 0.0f), TotalCycle);

if (PhaseTimer < GreenDurationSec)
{
CurrentState = EApexTrafficLightState::Green;
}
else if (PhaseTimer < GreenDurationSec + YellowDurationSec)
{
CurrentState = EApexTrafficLightState::Yellow;
}
else
{
CurrentState = EApexTrafficLightState::Red;
}

ApplyStateVisuals();
}

void AApexTrafficLightActor::Tick(float DeltaSeconds)
{
Super::Tick(DeltaSeconds);

const float TotalCycle = FMath::Max(GreenDurationSec + YellowDurationSec + RedDurationSec, 1.0f);
PhaseTimer = FMath::Fmod(PhaseTimer + DeltaSeconds, TotalCycle);

EApexTrafficLightState DesiredState = EApexTrafficLightState::Red;
if (PhaseTimer < GreenDurationSec)
{
DesiredState = EApexTrafficLightState::Green;
}
else if (PhaseTimer < GreenDurationSec + YellowDurationSec)
{
DesiredState = EApexTrafficLightState::Yellow;
}

if (DesiredState != CurrentState)
{
CurrentState = DesiredState;
ApplyStateVisuals();
OnLightStateChanged.Broadcast(CurrentState);
}
}

void AApexTrafficLightActor::ForceLightState(EApexTrafficLightState NewState)
{
if (NewState == EApexTrafficLightState::Green)
{
PhaseTimer = 0.0f;
}
else if (NewState == EApexTrafficLightState::Yellow)
{
PhaseTimer = GreenDurationSec;
}
else
{
PhaseTimer = GreenDurationSec + YellowDurationSec;
}

CurrentState = NewState;
ApplyStateVisuals();
OnLightStateChanged.Broadcast(CurrentState);
}

void AApexTrafficLightActor::ApplyStateVisuals()
{
if (!SignalMID)
{
return;
}

float StateValue = 0.0f; // 0 = Red, 1 = Yellow, 2 = Green
if (CurrentState == EApexTrafficLightState::Yellow) StateValue = 1.0f;
else if (CurrentState == EApexTrafficLightState::Green) StateValue = 2.0f;

SignalMID->SetScalarParameterValue(FName("LightState"), StateValue);
}