#include "Weather/ApexWeatherDirectorActor.h"
#include "Visual/ApexVisualDirectorActor.h"
#include "Visual/ApexVisualTypes.h"
#include "World/ApexWorldManagerSubsystem.h"
#include "Vehicle/ApexSportsCarPawn.h"
#include "Components/SceneComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "NiagaraComponent.h"
#include "NiagaraSystem.h"
#include "Kismet/GameplayStatics.h"
#include "Camera/PlayerCameraManager.h"
#include "Engine/World.h"

AApexWeatherDirectorActor::AApexWeatherDirectorActor()
{
PrimaryActorTick.bCanEverTick = true;

SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
SetRootComponent(SceneRoot);

RainNiagaraComp = CreateDefaultSubobject<UNiagaraComponent>(TEXT("RainNiagaraComp"));
RainNiagaraComp->SetupAttachment(SceneRoot);
RainNiagaraComp->bAutoActivate = false;
}

void AApexWeatherDirectorActor::BeginPlay()
{
Super::BeginPlay();

ResolveSceneReferences();

if (RainNiagaraSystem && RainNiagaraComp)
{
RainNiagaraComp->SetAsset(RainNiagaraSystem);
}

CurrentState.TimeOfDayHours = FMath::Fmod(FMath::Max(InitialTimeOfDayHours, 0.0f), 24.0f);
SetWeatherPreset(InitialWeather, true);
UpdateSunAndSky(0.0f);
UpdateFogAndVisuals();
UpdateRainEmitter();
UpdateVehicleWetness();
}

void AApexWeatherDirectorActor::ResolveSceneReferences()
{
if (!SunDirectionalLight)
{
SunDirectionalLight = Cast<ADirectionalLight>(UGameplayStatics::GetActorOfClass(this, ADirectionalLight::StaticClass()));
}
if (!SkyLightActor)
{
SkyLightActor = Cast<ASkyLight>(UGameplayStatics::GetActorOfClass(this, ASkyLight::StaticClass()));
}
if (!HeightFogActor)
{
HeightFogActor = Cast<AExponentialHeightFog>(UGameplayStatics::GetActorOfClass(this, AExponentialHeightFog::StaticClass()));
}
if (!VisualDirector)
{
VisualDirector = Cast<AApexVisualDirectorActor>(UGameplayStatics::GetActorOfClass(this, AApexVisualDirectorActor::StaticClass()));
}
}

void AApexWeatherDirectorActor::ComputePresetTargets(EApexWeatherPreset Preset, float& OutRain, float& OutFog, float& OutWind) const
{
switch (Preset)
{
case EApexWeatherPreset::Clear:
OutRain = 0.0f;
OutFog = 0.006f;
OutWind = 2.0f;
break;

case EApexWeatherPreset::Overcast:
OutRain = 0.0f;
OutFog = 0.018f;
OutWind = 4.5f;
break;

case EApexWeatherPreset::LightRain:
OutRain = 0.42f;
OutFog = 0.026f;
OutWind = 6.5f;
break;

case EApexWeatherPreset::HeavyRain:
OutRain = 1.0f;
OutFog = 0.042f;
OutWind = 11.5f;
break;

case EApexWeatherPreset::Fog:
OutRain = 0.05f;
OutFog = 0.085f;
OutWind = 1.5f;
break;
}
}

void AApexWeatherDirectorActor::SetWeatherPreset(EApexWeatherPreset Preset, bool bInstant)
{
CurrentState.WeatherPreset = Preset;
ComputePresetTargets(Preset, TargetRain, TargetFogDensity, TargetWindMs);
CurrentState.TargetRainIntensity = TargetRain;

if (bInstant)
{
CurrentState.RainIntensity = TargetRain;
CurrentState.FogDensity = TargetFogDensity;
CurrentState.WindSpeedMs = TargetWindMs;
CurrentState.RoadWetness = (TargetRain > 0.1f) ? FMath::Clamp(TargetRain * 0.92f, 0.0f, 1.0f) : 0.0f;
PuddleLevel = FMath::Clamp((CurrentState.RoadWetness - 0.25f) / 0.75f, 0.0f, 1.0f);
CurrentState.PuddleCoverage = PuddleLevel;
UpdateFogAndVisuals();
UpdateRainEmitter();
UpdateVehicleWetness();
OnWeatherUpdated.Broadcast(CurrentState);
}
}

void AApexWeatherDirectorActor::SetTimePreset(EApexTimePreset Preset)
{
switch (Preset)
{
case EApexTimePreset::Dawn:     SetTimeOfDay(6.25f);  break;
case EApexTimePreset::Morning:  SetTimeOfDay(9.50f);  break;
case EApexTimePreset::Midday:   SetTimeOfDay(13.00f); break;
case EApexTimePreset::Sunset:   SetTimeOfDay(19.50f); break;
case EApexTimePreset::Twilight: SetTimeOfDay(21.25f); break;
case EApexTimePreset::Night:    SetTimeOfDay(23.50f); break;
}
}

void AApexWeatherDirectorActor::SetTimeOfDay(float Hours0To24)
{
float Wrapped = FMath::Fmod(Hours0To24, 24.0f);
if (Wrapped < 0.0f)
{
Wrapped += 24.0f;
}
CurrentState.TimeOfDayHours = Wrapped;
UpdateSunAndSky(0.0f);
UpdateFogAndVisuals();
OnWeatherUpdated.Broadcast(CurrentState);
}

void AApexWeatherDirectorActor::SetTimeScale(float GameHoursPerRealMinute)
{
TimeScaleHoursPerMinute = FMath::Clamp(GameHoursPerRealMinute, 0.0f, 120.0f);
}

void AApexWeatherDirectorActor::SetRoadWetnessOverride(float Wetness01)
{
CurrentState.RoadWetness = FMath::Clamp(Wetness01, 0.0f, 1.0f);
PuddleLevel = FMath::Clamp((CurrentState.RoadWetness - 0.25f) / 0.75f, 0.0f, 1.0f);
CurrentState.PuddleCoverage = PuddleLevel;
UpdateFogAndVisuals();
UpdateVehicleWetness();
}

void AApexWeatherDirectorActor::Tick(float DeltaSeconds)
{
Super::Tick(DeltaSeconds);

UpdateWeatherSimulation(DeltaSeconds);
UpdateSunAndSky(DeltaSeconds);
UpdateFogAndVisuals();
UpdateRainEmitter();
UpdateVehicleWetness();

BroadcastAccum += DeltaSeconds;
if (BroadcastAccum >= 0.1f)
{
BroadcastAccum = 0.0f;
OnWeatherUpdated.Broadcast(CurrentState);
}
}

void AApexWeatherDirectorActor::UpdateWeatherSimulation(float DeltaSeconds)
{
if (bAdvanceTimeOfDay && TimeScaleHoursPerMinute > 0.0f)
{
const float DeltaHours = (TimeScaleHoursPerMinute / 60.0f) * DeltaSeconds;
CurrentState.TimeOfDayHours = FMath::Fmod(CurrentState.TimeOfDayHours + DeltaHours, 24.0f);
}

if (const UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
CurrentState.bInTunnel = WorldMgr->IsPlayerInTunnel();
}
else
{
CurrentState.bInTunnel = false;
}

// Smooth rainfall, fog and wind transitions
CurrentState.RainIntensity = FMath::FInterpTo(CurrentState.RainIntensity, TargetRain, DeltaSeconds, 0.35f);
CurrentState.FogDensity = FMath::FInterpTo(CurrentState.FogDensity, TargetFogDensity, DeltaSeconds, 0.30f);
CurrentState.WindSpeedMs = FMath::FInterpTo(CurrentState.WindSpeedMs, TargetWindMs, DeltaSeconds, 0.25f);

// Progressive wetting vs slow realistic evaporation
const float TargetWetness = FMath::Clamp(CurrentState.RainIntensity * 1.15f, 0.0f, 1.0f);
if (CurrentState.RoadWetness < TargetWetness)
{
const float Rate = RoadWetRatePerSec * FMath::Max(CurrentState.RainIntensity, 0.25f);
CurrentState.RoadWetness = FMath::Min(TargetWetness, CurrentState.RoadWetness + Rate * DeltaSeconds);
}
else if (CurrentState.RoadWetness > TargetWetness)
{
CurrentState.RoadWetness = FMath::Max(TargetWetness, CurrentState.RoadWetness - RoadDryRatePerSec * DeltaSeconds);
}

const float DesiredPuddles = FMath::Clamp((CurrentState.RoadWetness - 0.25f) / 0.75f, 0.0f, 1.0f);
PuddleLevel = FMath::FInterpTo(PuddleLevel, DesiredPuddles, DeltaSeconds, 0.08f);
CurrentState.PuddleCoverage = PuddleLevel;
}

void AApexWeatherDirectorActor::UpdateSunAndSky(float DeltaSeconds)
{
const float SunPhase = ((CurrentState.TimeOfDayHours - 6.0f) / 24.0f) * 2.0f * PI;
CurrentState.SunElevationDeg = FMath::Sin(SunPhase) * MaxSunElevationDeg;
const float SunAzimuthDeg = FMath::Fmod(90.0f + ((CurrentState.TimeOfDayHours - 6.0f) / 24.0f) * 360.0f, 360.0f);

CurrentState.NightFactor = FMath::GetMappedRangeValueClamped(
FVector2D(-8.0f, 6.0f),
FVector2D(1.0f, 0.0f),
CurrentState.SunElevationDeg);

const float RainDimming = FMath::Lerp(1.0f, 0.38f, CurrentState.RainIntensity);
const float OvercastDimming = (CurrentState.WeatherPreset == EApexWeatherPreset::Overcast) ? 0.62f : 1.0f;
const float WeatherDimming = RainDimming * OvercastDimming;

if (SunDirectionalLight)
{
if (UDirectionalLightComponent* SunComp = Cast<UDirectionalLightComponent>(SunDirectionalLight->GetLightComponent()))
{
SunComp->SetUseTemperature(true);

if (CurrentState.SunElevationDeg > -2.0f)
{
const float DayAlpha = FMath::Clamp(CurrentState.SunElevationDeg / 28.0f, 0.0f, 1.0f);
const float SunTempK = FMath::Lerp(2850.0f, 6350.0f, DayAlpha);
const float Intensity = MaxDaySunIntensity * FMath::Lerp(0.18f, 1.0f, DayAlpha) * WeatherDimming;

SunComp->SetWorldRotation(FRotator(-CurrentState.SunElevationDeg, SunAzimuthDeg, 0.0f));
SunComp->SetTemperature(SunTempK);
SunComp->SetIntensity(Intensity);
}
else
{
// Subtle moonlight opposite to sun direction
const float MoonElev = FMath::Clamp(-CurrentState.SunElevationDeg, 12.0f, MaxSunElevationDeg);
const float MoonAzimuth = FMath::Fmod(SunAzimuthDeg + 180.0f, 360.0f);

SunComp->SetWorldRotation(FRotator(-MoonElev, MoonAzimuth, 0.0f));
SunComp->SetTemperature(9200.0f);
SunComp->SetIntensity(MaxNightMoonIntensity * WeatherDimming);
}
}
}

if (SkyLightActor)
{
if (USkyLightComponent* SkyComp = SkyLightActor->GetLightComponent())
{
const float BaseSky = FMath::Lerp(DaySkyLightIntensity, NightSkyLightIntensity, CurrentState.NightFactor);
SkyComp->SetIntensity(BaseSky * FMath::Lerp(1.0f, 0.78f, CurrentState.RainIntensity));

if (bPeriodicSkyRecapture && DeltaSeconds > 0.0f)
{
SkyRecaptureTimer += DeltaSeconds;
if (SkyRecaptureTimer >= SkyRecaptureIntervalSec)
{
SkyRecaptureTimer = 0.0f;
SkyComp->RecaptureSky();
}
}
}
}
}

void AApexWeatherDirectorActor::UpdateFogAndVisuals()
{
if (HeightFogActor)
{
if (UExponentialHeightFogComponent* FogComp = HeightFogActor->GetComponent())
{
const float TunnelBoost = CurrentState.bInTunnel ? 0.55f : 1.0f;
FogComp->SetFogDensity(CurrentState.FogDensity * TunnelBoost);
FogComp->SetFogHeightFalloff(FMath::Lerp(0.22f, 0.06f, FMath::Clamp(CurrentState.FogDensity / 0.085f, 0.0f, 1.0f)));
FogComp->SetVolumetricFog(bEnableVolumetricFog);
FogComp->SetVolumetricFogExtinctionScale(FMath::Lerp(1.0f, 2.2f, CurrentState.RainIntensity));
}
}

if (VisualDirector)
{
FApexEnvironmentVisualParams Params;
Params.RoadWetness = CurrentState.RoadWetness;
Params.PuddleCoverage = CurrentState.PuddleCoverage;
Params.AsphaltDarkening = FMath::Lerp(0.0f, 0.65f, CurrentState.RoadWetness);
Params.RainRippleStrength = CurrentState.bInTunnel ? 0.0f : FMath::Clamp(CurrentState.RainIntensity * 0.95f, 0.0f, 1.0f);
Params.NightFactor = CurrentState.NightFactor;
Params.StreetlightEmissive = CurrentState.NightFactor * 22.0f;

VisualDirector->ApplyEnvironmentVisualParams(Params);
}
}

void AApexWeatherDirectorActor::UpdateRainEmitter()
{
if (!RainNiagaraComp || !RainNiagaraSystem)
{
return;
}

const bool bShouldRain = (!CurrentState.bInTunnel && CurrentState.RainIntensity > 0.01f);
if (bShouldRain)
{
FVector AnchorLoc = GetActorLocation();
if (const APlayerCameraManager* CamMgr = UGameplayStatics::GetPlayerCameraManager(this, 0))
{
AnchorLoc = CamMgr->GetCameraLocation();
}
else if (const APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0))
{
AnchorLoc = PlayerPawn->GetActorLocation();
}

RainNiagaraComp->SetWorldLocation(AnchorLoc + FVector(0.0f, 0.0f, RainSpawnHeightCm));
RainNiagaraComp->SetVariableFloat(FName("RainIntensity"), CurrentState.RainIntensity);
RainNiagaraComp->SetVariableVec3(FName("WindVector"), FVector(CurrentState.WindSpeedMs * 45.0f, CurrentState.WindSpeedMs * 18.0f, 0.0f));

if (!RainNiagaraComp->IsActive())
{
RainNiagaraComp->Activate(false);
}
}
else if (RainNiagaraComp->IsActive())
{
RainNiagaraComp->SetVariableFloat(FName("RainIntensity"), 0.0f);
RainNiagaraComp->Deactivate();
}
}

void AApexWeatherDirectorActor::UpdateVehicleWetness()
{
if (AApexSportsCarPawn* PlayerCar = Cast<AApexSportsCarPawn>(UGameplayStatics::GetPlayerPawn(this, 0)))
{
PlayerCar->SetRoadWetness(CurrentState.RoadWetness);
}
}