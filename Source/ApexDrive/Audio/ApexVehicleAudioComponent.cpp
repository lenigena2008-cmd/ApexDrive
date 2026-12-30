#include "Audio/ApexVehicleAudioComponent.h"
#include "Vehicle/ApexSportsCarPawn.h"
#include "Weather/ApexWeatherDirectorActor.h"
#include "World/ApexWorldManagerSubsystem.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundBase.h"
#include "Kismet/GameplayStatics.h"

UApexVehicleAudioComponent::UApexVehicleAudioComponent()
{
PrimaryComponentTick.bCanEverTick = false;
}

void UApexVehicleAudioComponent::BeginPlay()
{
Super::BeginPlay();

AApexSportsCarPawn* OwnerCar = Cast<AApexSportsCarPawn>(GetOwner());
if (!OwnerCar)
{
return;
}

EngineAudioComp = CreateLoopComponent(OwnerCar, EngineLoopSound);
ExhaustAudioComp = CreateLoopComponent(OwnerCar, ExhaustLoopSound);
TireAudioComp = CreateLoopComponent(OwnerCar, TireRollLoopSound);
WindAudioComp = CreateLoopComponent(OwnerCar, WindLoopSound);
RainAudioComp = CreateLoopComponent(OwnerCar, RainLoopSound);

OwnerCar->OnTelemetryUpdated.AddDynamic(this, &UApexVehicleAudioComponent::HandleTelemetryUpdated);

if (AApexWeatherDirectorActor* WeatherDir = Cast<AApexWeatherDirectorActor>(UGameplayStatics::GetActorOfClass(this, AApexWeatherDirectorActor::StaticClass())))
{
WeatherDir->OnWeatherUpdated.AddDynamic(this, &UApexVehicleAudioComponent::HandleWeatherUpdated);
HandleWeatherUpdated(WeatherDir->GetWeatherState());
}

if (UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
WorldMgr->OnTunnelStateChanged.AddDynamic(this, &UApexVehicleAudioComponent::HandleTunnelStateChanged);
bPlayerInTunnel = WorldMgr->IsPlayerInTunnel();
}

ApplyCabinInsulation(OwnerCar->GetTelemetry().ActiveCamera == EApexCameraMode::Cockpit || OwnerCar->GetTelemetry().ActiveCamera == EApexCameraMode::Dashboard);
}

void UApexVehicleAudioComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
TArray<UAudioComponent*> Comps = { EngineAudioComp, ExhaustAudioComp, TireAudioComp, WindAudioComp, RainAudioComp };
for (UAudioComponent* Comp : Comps)
{
if (IsValid(Comp))
{
Comp->Stop();
Comp->DestroyComponent();
}
}
Super::EndPlay(EndPlayReason);
}

UAudioComponent* UApexVehicleAudioComponent::CreateLoopComponent(AActor* OwnerActor, USoundBase* SoundAsset)
{
if (!OwnerActor || !SoundAsset || !OwnerActor->GetRootComponent())
{
return nullptr;
}

UAudioComponent* Comp = NewObject<UAudioComponent>(OwnerActor);
if (!Comp)
{
return nullptr;
}

Comp->SetSound(SoundAsset);
Comp->bAutoActivate = false;
Comp->bAutoDestroy = false;
Comp->SetupAttachment(OwnerActor->GetRootComponent());
Comp->RegisterComponent();
Comp->Play();
return Comp;
}

void UApexVehicleAudioComponent::ApplyCabinInsulation(bool bInteriorView)
{
bLastInteriorState = bInteriorView;
const float ExtVol = bInteriorView ? InteriorExteriorAttenuation : 1.0f;

if (EngineAudioComp)
{
EngineAudioComp->SetBoolParameter(FName("bIsInterior"), bInteriorView);
EngineAudioComp->SetLowPassFilterEnabled(bInteriorView);
EngineAudioComp->SetLowPassFilterFrequency(InteriorLowPassFreqHz * 1.4f);
}

if (ExhaustAudioComp)
{
ExhaustAudioComp->SetVolumeMultiplier(bInteriorView ? 0.55f : (bPlayerInTunnel ? 1.35f : 1.0f));
ExhaustAudioComp->SetLowPassFilterEnabled(bInteriorView || bPlayerInTunnel);
ExhaustAudioComp->SetLowPassFilterFrequency(bInteriorView ? InteriorLowPassFreqHz : TunnelLowPassFreqHz);
}

if (TireAudioComp)
{
TireAudioComp->SetVolumeMultiplier(ExtVol);
TireAudioComp->SetLowPassFilterEnabled(bInteriorView);
TireAudioComp->SetLowPassFilterFrequency(InteriorLowPassFreqHz);
}

if (WindAudioComp)
{
WindAudioComp->SetVolumeMultiplier(ExtVol);
WindAudioComp->SetLowPassFilterEnabled(bInteriorView);
WindAudioComp->SetLowPassFilterFrequency(InteriorLowPassFreqHz);
}

if (RainAudioComp)
{
RainAudioComp->SetBoolParameter(FName("bIsInterior"), bInteriorView);
RainAudioComp->SetVolumeMultiplier(bInteriorView ? 0.65f : 1.0f);
RainAudioComp->SetLowPassFilterEnabled(bInteriorView);
RainAudioComp->SetLowPassFilterFrequency(InteriorLowPassFreqHz);
}
}

void UApexVehicleAudioComponent::HandleTelemetryUpdated(const FApexVehicleTelemetry& Telemetry)
{
const bool bInterior = (Telemetry.ActiveCamera == EApexCameraMode::Cockpit || Telemetry.ActiveCamera == EApexCameraMode::Dashboard);
if (bInterior != bLastInteriorState)
{
ApplyCabinInsulation(bInterior);
}

const float RpmNorm = FMath::Clamp(Telemetry.RPM / FMath::Max(Telemetry.MaxRPM, 1000.0f), 0.0f, 1.0f);
const float SpeedAlpha = FMath::Clamp(Telemetry.SpeedKmh / 240.0f, 0.0f, 1.0f);
const float SlipProxy = (Telemetry.bTCSActive || Telemetry.bABSActive || Telemetry.bESCActive) ? 1.0f : 0.0f;

if (EngineAudioComp)
{
EngineAudioComp->SetFloatParameter(FName("RPM"), Telemetry.RPM);
EngineAudioComp->SetFloatParameter(FName("MaxRPM"), Telemetry.MaxRPM);
EngineAudioComp->SetFloatParameter(FName("Throttle"), Telemetry.ThrottleInput);
EngineAudioComp->SetFloatParameter(FName("Load"), FMath::Clamp(Telemetry.ThrottleInput * 0.7f + RpmNorm * 0.3f, 0.0f, 1.0f));
EngineAudioComp->SetIntParameter(FName("Gear"), Telemetry.Gear);
EngineAudioComp->SetPitchMultiplier(FMath::Lerp(0.65f, 1.85f, RpmNorm));
}

if (ExhaustAudioComp)
{
ExhaustAudioComp->SetFloatParameter(FName("RPM"), Telemetry.RPM);
ExhaustAudioComp->SetFloatParameter(FName("Throttle"), Telemetry.ThrottleInput);
ExhaustAudioComp->SetBoolParameter(FName("bInTunnel"), bPlayerInTunnel);
ExhaustAudioComp->SetPitchMultiplier(FMath::Lerp(0.7f, 1.7f, RpmNorm));
}

if (GearShiftOneShotSound && Telemetry.Gear != LastGear && Telemetry.Gear > 0 && LastGear > 0 && GetOwner())
{
UGameplayStatics::PlaySoundAttached(GearShiftOneShotSound, GetOwner()->GetRootComponent());
}
LastGear = Telemetry.Gear;

if (TireAudioComp)
{
TireAudioComp->SetFloatParameter(FName("SpeedKmh"), Telemetry.SpeedKmh);
TireAudioComp->SetFloatParameter(FName("RoadWetness"), Telemetry.RoadWetness);
TireAudioComp->SetFloatParameter(FName("SlipIntensity"), SlipProxy);
TireAudioComp->SetIntParameter(FName("SurfaceIndex"), static_cast<int32>(Telemetry.CurrentSurface));
TireAudioComp->SetVolumeMultiplier((bInterior ? InteriorExteriorAttenuation : 1.0f) * FMath::Lerp(0.05f, 1.0f, SpeedAlpha));
}

if (WindAudioComp)
{
WindAudioComp->SetFloatParameter(FName("SpeedKmh"), Telemetry.SpeedKmh);
WindAudioComp->SetFloatParameter(FName("bIsInterior"), bInterior ? 1.0f : 0.0f);
WindAudioComp->SetVolumeMultiplier((bInterior ? InteriorExteriorAttenuation : 1.0f) * FMath::Pow(SpeedAlpha, 1.4f));
}

if (RainAudioComp)
{
RainAudioComp->SetFloatParameter(FName("RainIntensity"), bPlayerInTunnel ? 0.0f : CurrentRainIntensity);
RainAudioComp->SetBoolParameter(FName("WiperActive"), Telemetry.WiperLevel > 0);
}
}

void UApexVehicleAudioComponent::HandleWeatherUpdated(const FApexWeatherState& WeatherState)
{
CurrentRainIntensity = WeatherState.RainIntensity;
if (RainAudioComp)
{
RainAudioComp->SetFloatParameter(FName("RainIntensity"), bPlayerInTunnel ? 0.0f : CurrentRainIntensity);
}
}

void UApexVehicleAudioComponent::HandleTunnelStateChanged(bool bInTunnel)
{
bPlayerInTunnel = bInTunnel;
ApplyCabinInsulation(bLastInteriorState);
}