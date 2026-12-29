#include "Weather/ApexVehicleWeatherEffectsComponent.h"
#include "Weather/ApexWeatherDirectorActor.h"
#include "Visual/ApexVehicleMaterialComponent.h"
#include "Vehicle/ApexSportsCarPawn.h"
#include "World/ApexWorldManagerSubsystem.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "ChaosVehicleWheel.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

UApexVehicleWeatherEffectsComponent::UApexVehicleWeatherEffectsComponent()
{
PrimaryComponentTick.bCanEverTick = false;
LastSplashTimePerWheel.Init(-10.0f, 4);
}

void UApexVehicleWeatherEffectsComponent::BeginPlay()
{
Super::BeginPlay();

if (AApexSportsCarPawn* OwnerCar = Cast<AApexSportsCarPawn>(GetOwner()))
{
CachedMaterialComp = OwnerCar->FindComponentByClass<UApexVehicleMaterialComponent>();
EnsureWheelSprayPool(OwnerCar);
OwnerCar->OnTelemetryUpdated.AddDynamic(this, &UApexVehicleWeatherEffectsComponent::HandleTelemetryUpdated);
}
}

void UApexVehicleWeatherEffectsComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
for (UNiagaraComponent* Comp : WheelSprayComponents)
{
if (IsValid(Comp))
{
Comp->DestroyComponent();
}
}
WheelSprayComponents.Empty();
Super::EndPlay(EndPlayReason);
}

void UApexVehicleWeatherEffectsComponent::EnsureWheelSprayPool(AActor* OwnerActor)
{
if (!OwnerActor || !WheelSpraySystem || WheelSprayComponents.Num() > 0)
{
return;
}

USceneComponent* Root = OwnerActor->GetRootComponent();
if (!Root)
{
return;
}

for (int32 i = 0; i < 4; ++i)
{
UNiagaraComponent* Comp = NewObject<UNiagaraComponent>(OwnerActor);
if (!Comp)
{
continue;
}
Comp->SetAsset(WheelSpraySystem);
Comp->bAutoActivate = false;
Comp->SetupAttachment(Root);
Comp->RegisterComponent();
WheelSprayComponents.Add(Comp);
}
}

void UApexVehicleWeatherEffectsComponent::HandleTelemetryUpdated(const FApexVehicleTelemetry& Telemetry)
{
UWorld* World = GetWorld();
AApexSportsCarPawn* OwnerCar = Cast<AApexSportsCarPawn>(GetOwner());
if (!World || !OwnerCar)
{
return;
}

const float Now = World->GetTimeSeconds();
const float Dt = (LastUpdateTime < 0.0f) ? 0.0f : FMath::Clamp(Now - LastUpdateTime, 0.0f, 0.25f);
LastUpdateTime = Now;

UpdateWheelEffects(OwnerCar, Telemetry, Now);
UpdateWindshieldDroplets(Telemetry, Dt);
}

void UApexVehicleWeatherEffectsComponent::UpdateWheelEffects(AApexSportsCarPawn* OwnerCar, const FApexVehicleTelemetry& Telemetry, float Now)
{
UChaosWheeledVehicleMovementComponent* MoveComp = Cast<UChaosWheeledVehicleMovementComponent>(OwnerCar->GetVehicleMovementComponent());
if (!MoveComp)
{
return;
}

const int32 NumWheels = FMath::Min(MoveComp->GetNumWheels(), 4);
const float SpeedMs = Telemetry.SpeedKmh / 3.6f;
const float SpeedAlpha = FMath::Clamp((Telemetry.SpeedKmh - MinSpraySpeedKmh) / 140.0f, 0.0f, 1.0f);

for (int32 i = 0; i < NumWheels; ++i)
{
const FWheelStatus& Status = MoveComp->GetWheelState(i);
const bool bWheelWet = (Telemetry.RoadWetness > 0.15f);
const UPhysicalMaterial* PhysMat = Status.PhysMaterial.Get();
const bool bWheelInPuddle = PhysMat && (PhysMat->GetName().ToLower().Contains(TEXT("puddle")) || PhysMat->GetName().ToLower().Contains(TEXT("water")));

if (WheelSprayComponents.IsValidIndex(i) && WheelSprayComponents[i])
{
UNiagaraComponent* SprayComp = WheelSprayComponents[i];
const bool bShouldSpray = Status.bInContact && bWheelWet && Telemetry.SpeedKmh >= MinSpraySpeedKmh;

if (bShouldSpray)
{
const float PuddleBoost = bWheelInPuddle ? 1.6f : 1.0f;
const float Intensity = FMath::Clamp(SpeedAlpha * Telemetry.RoadWetness * PuddleBoost, 0.0f, 1.5f);

SprayComp->SetWorldLocation(Status.ContactPoint);
SprayComp->SetWorldRotation(OwnerCar->GetActorRotation());
SprayComp->SetVariableFloat(FName("SprayIntensity"), Intensity);
SprayComp->SetVariableFloat(FName("CarSpeedMs"), SpeedMs);

if (!SprayComp->IsActive())
{
SprayComp->Activate(false);
}
}
else if (SprayComp->IsActive())
{
SprayComp->SetVariableFloat(FName("SprayIntensity"), 0.0f);
SprayComp->Deactivate();
}
}

// Burst splash when driving through a puddle at speed
if (PuddleSplashSystem && Status.bInContact && bWheelInPuddle && Telemetry.SpeedKmh >= MinSplashSpeedKmh)
{
if (!LastSplashTimePerWheel.IsValidIndex(i))
{
LastSplashTimePerWheel.SetNumZeroed(4);
}

if ((Now - LastSplashTimePerWheel[i]) >= PuddleSplashCooldownSec)
{
LastSplashTimePerWheel[i] = Now;
const float SplashScale = FMath::Clamp(Telemetry.SpeedKmh / 100.0f, 0.5f, 1.8f);
if (UNiagaraComponent* SplashComp = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
GetWorld(),
PuddleSplashSystem,
Status.ContactPoint,
OwnerCar->GetActorRotation(),
FVector(SplashScale),
true,
true))
{
SplashComp->SetVariableFloat(FName("SplashScale"), SplashScale);
}
}
}
}
}

void UApexVehicleWeatherEffectsComponent::UpdateWindshieldDroplets(const FApexVehicleTelemetry& Telemetry, float DeltaSeconds)
{
float RainIntensity = 0.0f;
bool bInTunnel = false;

if (const UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
bInTunnel = WorldMgr->IsPlayerInTunnel();
}

if (const AApexWeatherDirectorActor* WeatherDir = Cast<AApexWeatherDirectorActor>(UGameplayStatics::GetActorOfClass(this, AApexWeatherDirectorActor::StaticClass())))
{
RainIntensity = WeatherDir->GetWeatherState().RainIntensity;
}
else
{
RainIntensity = Telemetry.RoadWetness * 0.5f;
}

if (!bInTunnel && RainIntensity > 0.02f)
{
GlassDropletDensity = FMath::Clamp(GlassDropletDensity + RainIntensity * DropletAccumulateRate * DeltaSeconds, 0.0f, 1.0f);
}
else
{
GlassDropletDensity = FMath::Clamp(GlassDropletDensity - 0.04f * DeltaSeconds, 0.0f, 1.0f);
}

// Active windshield wiper clearing when blade sweeps across glass
if (Telemetry.WiperLevel > 0 && Telemetry.WiperAngleDeg > 8.0f)
{
const float LevelBoost = static_cast<float>(Telemetry.WiperLevel) * 0.45f;
GlassDropletDensity = FMath::Clamp(GlassDropletDensity - WiperClearStrength * LevelBoost * DeltaSeconds, 0.0f, 1.0f);
}

RainFlowSpeed = FMath::Lerp(0.18f, 2.8f, FMath::Clamp(Telemetry.SpeedKmh / 150.0f, 0.0f, 1.0f));

if (UApexVehicleMaterialComponent* MatComp = CachedMaterialComp.Get())
{
MatComp->SetWindshieldRainParams(GlassDropletDensity, RainFlowSpeed);
}

OnWindshieldRainUpdated.Broadcast(GlassDropletDensity, RainFlowSpeed, Telemetry.WiperAngleDeg);
}