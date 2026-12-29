#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Weather/ApexWeatherTypes.h"
#include "ApexWeatherDirectorActor.generated.h"

class USceneComponent;
class UNiagaraComponent;
class UNiagaraSystem;
class ADirectionalLight;
class ASkyLight;
class AExponentialHeightFog;
class AApexVisualDirectorActor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnApexWeatherChanged, const FApexWeatherState&, State);

UCLASS()
class APEXDRIVE_API AApexWeatherDirectorActor : public AActor
{
GENERATED_BODY()

public:
AApexWeatherDirectorActor();

virtual void BeginPlay() override;
virtual void Tick(float DeltaSeconds) override;

UFUNCTION(BlueprintCallable, Category = "Apex|Weather")
void SetWeatherPreset(EApexWeatherPreset Preset, bool bInstant = false);

UFUNCTION(BlueprintCallable, Category = "Apex|Weather")
void SetTimePreset(EApexTimePreset Preset);

UFUNCTION(BlueprintCallable, Category = "Apex|Weather")
void SetTimeOfDay(float Hours0To24);

UFUNCTION(BlueprintCallable, Category = "Apex|Weather")
void SetTimeScale(float GameHoursPerRealMinute);

UFUNCTION(BlueprintCallable, Category = "Apex|Weather")
void SetRoadWetnessOverride(float Wetness01);

UFUNCTION(BlueprintPure, Category = "Apex|Weather")
const FApexWeatherState& GetWeatherState() const { return CurrentState; }

UFUNCTION(BlueprintPure, Category = "Apex|Weather")
bool IsHeadlightsRecommended() const { return CurrentState.NightFactor > 0.25f || CurrentState.RainIntensity > 0.45f || CurrentState.FogDensity > 0.04f; }

UPROPERTY(BlueprintAssignable, Category = "Apex|Weather")
FOnApexWeatherChanged OnWeatherUpdated;

protected:
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Weather")
TObjectPtr<USceneComponent> SceneRoot;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Weather")
TObjectPtr<UNiagaraComponent> RainNiagaraComp;

// Scene references (auto-resolved in BeginPlay if left unassigned)
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|References")
TObjectPtr<ADirectionalLight> SunDirectionalLight;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|References")
TObjectPtr<ASkyLight> SkyLightActor;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|References")
TObjectPtr<AExponentialHeightFog> HeightFogActor;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|References")
TObjectPtr<AApexVisualDirectorActor> VisualDirector;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Rain")
TObjectPtr<UNiagaraSystem> RainNiagaraSystem;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Rain")
float RainSpawnHeightCm = 650.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Initial")
EApexWeatherPreset InitialWeather = EApexWeatherPreset::Clear;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Initial", meta = (ClampMin = "0.0", ClampMax = "24.0"))
float InitialTimeOfDayHours = 10.5f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Cycle")
bool bAdvanceTimeOfDay = true;

// 1.0 = 1 game hour every real minute (60x real time). Set 0 to freeze sun.
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Cycle", meta = (ClampMin = "0.0", ClampMax = "120.0"))
float TimeScaleHoursPerMinute = 0.5f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Cycle", meta = (ClampMin = "10.0", ClampMax = "85.0"))
float MaxSunElevationDeg = 60.0f;

// Match the unit mode of your scene DirectionalLight (e.g. ~10 unitless or ~75000 Lux)
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Lighting")
float MaxDaySunIntensity = 10.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Lighting")
float MaxNightMoonIntensity = 0.25f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Lighting")
float DaySkyLightIntensity = 1.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Lighting")
float NightSkyLightIntensity = 0.16f;

// Enable only if SkyLight Real Time Capture is turned OFF
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Lighting")
bool bPeriodicSkyRecapture = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Lighting", meta = (ClampMin = "1.0"))
float SkyRecaptureIntervalSec = 6.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Wetness")
float RoadWetRatePerSec = 0.045f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Wetness")
float RoadDryRatePerSec = 0.012f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Weather|Fog")
bool bEnableVolumetricFog = true;

private:
void ResolveSceneReferences();
void ComputePresetTargets(EApexWeatherPreset Preset, float& OutRain, float& OutFog, float& OutWind) const;
void UpdateWeatherSimulation(float DeltaSeconds);
void UpdateSunAndSky(float DeltaSeconds);
void UpdateFogAndVisuals();
void UpdateRainEmitter();
void UpdateVehicleWetness();

FApexWeatherState CurrentState;

float TargetRain = 0.0f;
float TargetFogDensity = 0.008f;
float TargetWindMs = 2.0f;
float PuddleLevel = 0.0f;
float SkyRecaptureTimer = 0.0f;
float BroadcastAccum = 0.0f;
};