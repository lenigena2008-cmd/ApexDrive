#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Vehicle/ApexVehicleTypes.h"
#include "Weather/ApexWeatherTypes.h"
#include "ApexVehicleAudioComponent.generated.h"

class USoundBase;
class UAudioComponent;

UCLASS(ClassGroup = (Apex), meta = (BlueprintSpawnableComponent))
class APEXDRIVE_API UApexVehicleAudioComponent : public UActorComponent
{
GENERATED_BODY()

public:
UApexVehicleAudioComponent();

virtual void BeginPlay() override;
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

protected:
UFUNCTION()
void HandleTelemetryUpdated(const FApexVehicleTelemetry& Telemetry);

UFUNCTION()
void HandleWeatherUpdated(const FApexWeatherState& WeatherState);

UFUNCTION()
void HandleTunnelStateChanged(bool bInTunnel);

// Assign MetaSounds or looping SoundWaves in BP_ArdenneGT8
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Audio|Assets")
TObjectPtr<USoundBase> EngineLoopSound;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Audio|Assets")
TObjectPtr<USoundBase> ExhaustLoopSound;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Audio|Assets")
TObjectPtr<USoundBase> GearShiftOneShotSound;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Audio|Assets")
TObjectPtr<USoundBase> TireRollLoopSound;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Audio|Assets")
TObjectPtr<USoundBase> WindLoopSound;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Audio|Assets")
TObjectPtr<USoundBase> RainLoopSound;

// Interior sound insulation tuning (Cockpit & Dashboard cameras)
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Audio|Interior")
float InteriorLowPassFreqHz = 1850.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Audio|Interior")
float TunnelLowPassFreqHz = 3200.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Audio|Interior", meta = (ClampMin = "0.1", ClampMax = "1.0"))
float InteriorExteriorAttenuation = 0.42f;

private:
UAudioComponent* CreateLoopComponent(AActor* OwnerActor, USoundBase* SoundAsset);
void ApplyCabinInsulation(bool bInteriorView);

UPROPERTY(Transient)
TObjectPtr<UAudioComponent> EngineAudioComp;

UPROPERTY(Transient)
TObjectPtr<UAudioComponent> ExhaustAudioComp;

UPROPERTY(Transient)
TObjectPtr<UAudioComponent> TireAudioComp;

UPROPERTY(Transient)
TObjectPtr<UAudioComponent> WindAudioComp;

UPROPERTY(Transient)
TObjectPtr<UAudioComponent> RainAudioComp;

int32 LastGear = 0;
bool bLastInteriorState = false;
bool bPlayerInTunnel = false;
float CurrentRainIntensity = 0.0f;
};