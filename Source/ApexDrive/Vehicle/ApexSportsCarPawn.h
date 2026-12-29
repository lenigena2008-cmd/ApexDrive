#pragma once

#include "CoreMinimal.h"
#include "WheeledVehiclePawn.h"
#include "InputActionValue.h"
#include "Vehicle/ApexVehicleTypes.h"
#include "ApexSportsCarPawn.generated.h"

class UCameraComponent;
class USpringArmComponent;
class USpotLightComponent;
class UPointLightComponent;
class UInputAction;
class UPhysicalMaterial;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnApexTelemetryUpdated, const FApexVehicleTelemetry&, Telemetry);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnApexCameraChanged, EApexCameraMode, NewCamera);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnApexSurfaceChanged, EApexDriveSurface, NewSurface);

UCLASS()
class APEXDRIVE_API AApexSportsCarPawn : public AWheeledVehiclePawn
{
GENERATED_BODY()

public:
AApexSportsCarPawn(const FObjectInitializer& ObjectInitializer);

virtual void BeginPlay() override;
virtual void Tick(float DeltaSeconds) override;
virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

UFUNCTION(BlueprintCallable, Category = "Apex|Vehicle")
void SetCameraMode(EApexCameraMode NewMode);

UFUNCTION(BlueprintCallable, Category = "Apex|Vehicle")
void CycleCameraMode();

UFUNCTION(BlueprintCallable, Category = "Apex|Weather")
void SetRoadWetness(float NewWetness01);

UFUNCTION(BlueprintPure, Category = "Apex|Telemetry")
const FApexVehicleTelemetry& GetTelemetry() const { return Telemetry; }

UFUNCTION(BlueprintCallable, Category = "Apex|Lights")
void ToggleHeadlights();

UFUNCTION(BlueprintCallable, Category = "Apex|Lights")
void ToggleHighBeams();

UFUNCTION(BlueprintCallable, Category = "Apex|Lights")
void SetTurnSignal(EApexTurnSignal Signal);

UFUNCTION(BlueprintCallable, Category = "Apex|Wipers")
void CycleWiperLevel();

UFUNCTION(BlueprintCallable, Category = "Apex|Assists")
void ToggleABS();

UFUNCTION(BlueprintCallable, Category = "Apex|Assists")
void ToggleTCS();

UFUNCTION(BlueprintCallable, Category = "Apex|Assists")
void ToggleESC();

UFUNCTION(BlueprintCallable, Category = "Apex|Vehicle")
void ResetVehicleUpright();

UPROPERTY(BlueprintAssignable, Category = "Apex|Events")
FOnApexTelemetryUpdated OnTelemetryUpdated;

UPROPERTY(BlueprintAssignable, Category = "Apex|Events")
FOnApexCameraChanged OnCameraChanged;

UPROPERTY(BlueprintAssignable, Category = "Apex|Events")
FOnApexSurfaceChanged OnSurfaceChanged;

protected:
// Cameras
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Cameras")
TObjectPtr<USpringArmComponent> ChaseSpringArm;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Cameras")
TObjectPtr<UCameraComponent> ChaseCamera;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Cameras")
TObjectPtr<USpringArmComponent> CinematicSpringArm;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Cameras")
TObjectPtr<UCameraComponent> CinematicCamera;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Cameras")
TObjectPtr<UCameraComponent> CockpitCamera;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Cameras")
TObjectPtr<UCameraComponent> DashboardCamera;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Cameras")
TObjectPtr<UCameraComponent> HoodCamera;

// Lights
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Lights")
TObjectPtr<USpotLightComponent> LeftHeadlight;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Lights")
TObjectPtr<USpotLightComponent> RightHeadlight;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Lights")
TObjectPtr<UPointLightComponent> DashboardGlowLight;

// Enhanced Input Actions (assigned in BP_ArdenneGT8)
UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ThrottleAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> BrakeAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> SteeringAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> HandbrakeAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> LookAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> SwitchCameraAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ShiftUpAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ShiftDownAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ToggleTransmissionAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ToggleHeadlightsAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ToggleHighBeamsAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> LeftSignalAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> RightSignalAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> HazardSignalAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> CycleWipersAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ToggleABSAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ToggleTCSAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ToggleESCAction;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputAction> ResetVehicleAction;

// Vehicle Assist & Tuning
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Assists")
bool bABSEnabled = true;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Assists")
bool bTCSEnabled = true;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Assists")
bool bESCEnabled = true;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Physics")
float WheelbaseMeters = 2.68f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Physics")
float BaseFrontFriction = 3.25f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Physics")
float BaseRearFriction = 3.45f;

private:
void OnThrottle(const FInputActionValue& Value);
void OnBrake(const FInputActionValue& Value);
void OnSteering(const FInputActionValue& Value);
void OnHandbrakeStarted(const FInputActionValue& Value);
void OnHandbrakeCompleted(const FInputActionValue& Value);
void OnLook(const FInputActionValue& Value);
void OnShiftUp();
void OnShiftDown();
void OnToggleTransmission();
void OnLeftSignalPressed();
void OnRightSignalPressed();
void OnHazardSignalPressed();

void ConfigureDefaultPowertrain();
void ApplyElectronicAssists(float DeltaSeconds);
void UpdateSurfaceGrip();
void UpdateCameras(float DeltaSeconds);
void UpdateLightsAndWipers(float DeltaSeconds);
void UpdateTelemetry();
EApexDriveSurface ClassifySurface(const UPhysicalMaterial* PhysMat) const;
float GetSurfaceBaseGripMultiplier(EApexDriveSurface Surface) const;

FApexVehicleTelemetry Telemetry;

float RawThrottle = 0.0f;
float RawBrake = 0.0f;
float RawSteering = 0.0f;
bool bHandbrakeHeld = false;
bool bAutomaticTransmission = true;

float RoadWetness = 0.0f;
EApexCameraMode ActiveCameraMode = EApexCameraMode::Chase;
EApexTurnSignal ActiveTurnSignal = EApexTurnSignal::Off;
int32 WiperLevel = 0; // 0=Off, 1=Intermittent, 2=Low, 3=High
bool bHeadlightsOn = false;
bool bHighBeamsOn = false;

// Camera state
FVector BaseCockpitRelativeLoc = FVector::ZeroVector;
FVector BaseDashboardRelativeLoc = FVector::ZeroVector;
FVector PreviousLocalVelocity = FVector::ZeroVector;
float ChaseYawOffset = 0.0f;
float ChasePitchOffset = -10.0f;
float TimeSinceLookInput = 10.0f;
float CockpitYawOffset = 0.0f;
float CockpitPitchOffset = 0.0f;
float CinematicAngle = 0.0f;

// Blinkers & Wipers state
float SignalTimer = 0.0f;
bool bBlinkPhaseOn = false;
float WiperTimer = 0.0f;
float WiperAngleDeg = 0.0f;
};