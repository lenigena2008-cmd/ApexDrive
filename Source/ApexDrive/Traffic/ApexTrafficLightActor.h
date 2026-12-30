#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Traffic/ApexTrafficTypes.h"
#include "ApexTrafficLightActor.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UMaterialInstanceDynamic;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnApexTrafficLightChanged, EApexTrafficLightState, NewState);

UCLASS()
class APEXDRIVE_API AApexTrafficLightActor : public AActor
{
GENERATED_BODY()

public:
AApexTrafficLightActor();

virtual void BeginPlay() override;
virtual void Tick(float DeltaSeconds) override;

UFUNCTION(BlueprintPure, Category = "Apex|Traffic")
EApexTrafficLightState GetLightState() const { return CurrentState; }

UFUNCTION(BlueprintPure, Category = "Apex|Traffic")
float GetStopDistanceCm() const { return StopDistanceCm; }

UFUNCTION(BlueprintCallable, Category = "Apex|Traffic")
void ForceLightState(EApexTrafficLightState NewState);

UPROPERTY(BlueprintAssignable, Category = "Apex|Traffic")
FOnApexTrafficLightChanged OnLightStateChanged;

protected:
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Traffic")
TObjectPtr<USceneComponent> SceneRoot;

// Orient actor +X forward toward the approaching vehicles
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Traffic")
TObjectPtr<UStaticMeshComponent> SignalPoleMesh;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Timing", meta = (ClampMin = "2.0"))
float GreenDurationSec = 14.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Timing", meta = (ClampMin = "1.0"))
float YellowDurationSec = 3.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Timing", meta = (ClampMin = "2.0"))
float RedDurationSec = 14.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Timing", meta = (ClampMin = "0.0"))
float InitialPhaseOffsetSec = 0.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Detection")
float StopDistanceCm = 750.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Traffic|Visual")
int32 SignalEmissiveSlotIndex = -1;

private:
void ApplyStateVisuals();

EApexTrafficLightState CurrentState = EApexTrafficLightState::Green;
float PhaseTimer = 0.0f;

UPROPERTY(Transient)
TObjectPtr<UMaterialInstanceDynamic> SignalMID;
};