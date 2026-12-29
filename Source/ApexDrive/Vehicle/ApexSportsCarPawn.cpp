#include "Vehicle/ApexSportsCarPawn.h"
#include "Vehicle/ApexWheelFront.h"
#include "Vehicle/ApexWheelRear.h"
#include "ChaosWheeledVehicleMovementComponent.h"
#include "ChaosVehicleWheel.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Components/SpotLightComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputAction.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Engine/World.h"

AApexSportsCarPawn::AApexSportsCarPawn(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
{
PrimaryActorTick.bCanEverTick = true;
bUseControllerRotationYaw = false;
bUseControllerRotationPitch = false;
bUseControllerRotationRoll = false;

// Exterior Chase Camera
ChaseSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("ChaseSpringArm"));
ChaseSpringArm->SetupAttachment(GetMesh());
ChaseSpringArm->TargetArmLength = 520.0f;
ChaseSpringArm->SocketOffset = FVector(0.0f, 0.0f, 150.0f);
ChaseSpringArm->SetRelativeRotation(FRotator(-10.0f, 0.0f, 0.0f));
ChaseSpringArm->bDoCollisionTest = true;
ChaseSpringArm->bEnableCameraLag = true;
ChaseSpringArm->CameraLagSpeed = 9.0f;
ChaseSpringArm->bEnableCameraRotationLag = true;
ChaseSpringArm->CameraRotationLagSpeed = 7.5f;
ChaseSpringArm->bUsePawnControlRotation = false;

ChaseCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("ChaseCamera"));
ChaseCamera->SetupAttachment(ChaseSpringArm, USpringArmComponent::SocketName);
ChaseCamera->FieldOfView = 78.0f;
ChaseCamera->bAutoActivate = true;

// Exterior Cinematic Camera
CinematicSpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CinematicSpringArm"));
CinematicSpringArm->SetupAttachment(GetMesh());
CinematicSpringArm->TargetArmLength = 420.0f;
CinematicSpringArm->SocketOffset = FVector(0.0f, 0.0f, 85.0f);
CinematicSpringArm->bDoCollisionTest = true;
CinematicSpringArm->bEnableCameraLag = true;
CinematicSpringArm->CameraLagSpeed = 5.0f;

CinematicCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("CinematicCamera"));
CinematicCamera->SetupAttachment(CinematicSpringArm, USpringArmComponent::SocketName);
CinematicCamera->FieldOfView = 60.0f;
CinematicCamera->bAutoActivate = false;

// Interior Cockpit Camera (LHD Europe)
CockpitCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("CockpitCamera"));
CockpitCamera->SetupAttachment(GetMesh());
CockpitCamera->SetRelativeLocation(FVector(-12.0f, -38.0f, 114.0f));
CockpitCamera->FieldOfView = 82.0f;
CockpitCamera->bAutoActivate = false;
BaseCockpitRelativeLoc = CockpitCamera->GetRelativeLocation();

// Dashboard Camera
DashboardCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("DashboardCamera"));
DashboardCamera->SetupAttachment(GetMesh());
DashboardCamera->SetRelativeLocation(FVector(25.0f, -38.0f, 110.0f));
DashboardCamera->FieldOfView = 86.0f;
DashboardCamera->bAutoActivate = false;
BaseDashboardRelativeLoc = DashboardCamera->GetRelativeLocation();

// Hood Camera
HoodCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("HoodCamera"));
HoodCamera->SetupAttachment(GetMesh());
HoodCamera->SetRelativeLocation(FVector(135.0f, 0.0f, 96.0f));
HoodCamera->FieldOfView = 84.0f;
HoodCamera->bAutoActivate = false;

// Headlights (European low/high beam setup)
LeftHeadlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("LeftHeadlight"));
LeftHeadlight->SetupAttachment(GetMesh());
LeftHeadlight->SetRelativeLocation(FVector(205.0f, -68.0f, 68.0f));
LeftHeadlight->SetRelativeRotation(FRotator(-4.0f, 0.0f, 0.0f));
LeftHeadlight->IntensityUnits = ELightUnits::Lumens;
LeftHeadlight->SetIntensity(26000.0f);
LeftHeadlight->SetAttenuationRadius(6500.0f);
LeftHeadlight->SetInnerConeAngle(14.0f);
LeftHeadlight->SetOuterConeAngle(32.0f);
LeftHeadlight->SetLightColor(FLinearColor(0.95f, 0.97f, 1.0f));
LeftHeadlight->SetVisibility(false);

RightHeadlight = CreateDefaultSubobject<USpotLightComponent>(TEXT("RightHeadlight"));
RightHeadlight->SetupAttachment(GetMesh());
RightHeadlight->SetRelativeLocation(FVector(205.0f, 68.0f, 68.0f));
RightHeadlight->SetRelativeRotation(FRotator(-4.0f, 0.0f, 0.0f));
RightHeadlight->IntensityUnits = ELightUnits::Lumens;
RightHeadlight->SetIntensity(26000.0f);
RightHeadlight->SetAttenuationRadius(6500.0f);
RightHeadlight->SetInnerConeAngle(14.0f);
RightHeadlight->SetOuterConeAngle(32.0f);
RightHeadlight->SetLightColor(FLinearColor(0.95f, 0.97f, 1.0f));
RightHeadlight->SetVisibility(false);

// Subtle cockpit instrument illumination
DashboardGlowLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("DashboardGlowLight"));
DashboardGlowLight->SetupAttachment(GetMesh());
DashboardGlowLight->SetRelativeLocation(FVector(38.0f, -38.0f, 96.0f));
DashboardGlowLight->IntensityUnits = ELightUnits::Lumens;
DashboardGlowLight->SetIntensity(6.0f);
DashboardGlowLight->SetAttenuationRadius(80.0f);
DashboardGlowLight->SetLightColor(FLinearColor(0.75f, 0.85f, 1.0f));
DashboardGlowLight->SetCastShadows(false);
DashboardGlowLight->SetVisibility(false);

ConfigureDefaultPowertrain();
}

void AApexSportsCarPawn::ConfigureDefaultPowertrain()
{
UChaosWheeledVehicleMovementComponent* VehicleMovement = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent());
if (!VehicleMovement)
{
return;
}

// Ardenne GT8 - 1,420 kg curb weight
VehicleMovement->Mass = 1420.0f;
VehicleMovement->bEnableCenterOfMassOverride = true;
VehicleMovement->CenterOfMassOverride = FVector(12.0f, 0.0f, 44.0f);
VehicleMovement->ChassisWidth = 192.0f;
VehicleMovement->ChassisHeight = 122.0f;
VehicleMovement->DragCoefficient = 0.29f;
VehicleMovement->DownforceCoefficient = 0.35f;

// Wheel setups (override bone names in BP_ArdenneGT8 to match your skeletal mesh)
VehicleMovement->WheelSetups.SetNum(4);

VehicleMovement->WheelSetups[0].WheelClass = UApexWheelFront::StaticClass();
VehicleMovement->WheelSetups[0].BoneName = FName("PhysWheel_FL");
VehicleMovement->WheelSetups[0].AdditionalOffset = FVector::ZeroVector;

VehicleMovement->WheelSetups[1].WheelClass = UApexWheelFront::StaticClass();
VehicleMovement->WheelSetups[1].BoneName = FName("PhysWheel_FR");
VehicleMovement->WheelSetups[1].AdditionalOffset = FVector::ZeroVector;

VehicleMovement->WheelSetups[2].WheelClass = UApexWheelRear::StaticClass();
VehicleMovement->WheelSetups[2].BoneName = FName("PhysWheel_BL");
VehicleMovement->WheelSetups[2].AdditionalOffset = FVector::ZeroVector;

VehicleMovement->WheelSetups[3].WheelClass = UApexWheelRear::StaticClass();
VehicleMovement->WheelSetups[3].BoneName = FName("PhysWheel_BR");
VehicleMovement->WheelSetups[3].AdditionalOffset = FVector::ZeroVector;

// 4.0L Twin-Turbo V8: normalized 0..1 curve scaled by MaxTorque (650 Nm)
VehicleMovement->EngineSetup.MaxTorque = 650.0f;
VehicleMovement->EngineSetup.MaxRPM = 8500.0f;
VehicleMovement->EngineSetup.EngineIdleRPM = 950.0f;
VehicleMovement->EngineSetup.EngineBrakeEffect = 0.22f;
VehicleMovement->EngineSetup.EngineRevUpMOI = 4.2f;
VehicleMovement->EngineSetup.EngineRevDownRate = 650.0f;

FRichCurve* TorqueCurve = VehicleMovement->EngineSetup.TorqueCurve.GetRichCurve();
TorqueCurve->Reset();
TorqueCurve->AddKey(900.0f, 0.55f);
TorqueCurve->AddKey(2000.0f, 0.78f);
TorqueCurve->AddKey(3200.0f, 0.96f);
TorqueCurve->AddKey(4500.0f, 1.00f);
TorqueCurve->AddKey(6200.0f, 0.95f);
TorqueCurve->AddKey(7400.0f, 0.87f);
TorqueCurve->AddKey(8500.0f, 0.72f);

// 7-speed Dual-Clutch Transmission
VehicleMovement->TransmissionSetup.bUseAutomaticGears = true;
VehicleMovement->TransmissionSetup.bUseAutoReverse = true;
VehicleMovement->TransmissionSetup.GearChangeTime = 0.14f;
VehicleMovement->TransmissionSetup.FinalRatio = 3.55f;
VehicleMovement->TransmissionSetup.ChangeUpRPM = 7600.0f;
VehicleMovement->TransmissionSetup.ChangeDownRPM = 2600.0f;
VehicleMovement->TransmissionSetup.TransmissionEfficiency = 0.92f;
VehicleMovement->TransmissionSetup.ForwardGearRatios = { 3.10f, 2.15f, 1.56f, 1.19f, 0.94f, 0.76f, 0.62f };
VehicleMovement->TransmissionSetup.ReverseGearRatios = { -3.20f };

// Rear-biased AWD (28% front / 72% rear)
VehicleMovement->DifferentialSetup.DifferentialType = EVehicleDifferential::AllWheelDrive;
VehicleMovement->DifferentialSetup.FrontRearSplit = 0.72f;

// Ackermann Steering
VehicleMovement->SteeringSetup.SteeringType = ESteeringType::Ackermann;
VehicleMovement->SteeringSetup.AngleRatio = 0.72f;
FRichCurve* SteerCurve = VehicleMovement->SteeringSetup.SteeringCurve.GetRichCurve();
SteerCurve->Reset();
SteerCurve->AddKey(0.0f, 1.00f);
SteerCurve->AddKey(60.0f, 0.72f);
SteerCurve->AddKey(140.0f, 0.45f);
SteerCurve->AddKey(260.0f, 0.28f);
}

void AApexSportsCarPawn::BeginPlay()
{
Super::BeginPlay();
BaseCockpitRelativeLoc = CockpitCamera->GetRelativeLocation();
BaseDashboardRelativeLoc = DashboardCamera->GetRelativeLocation();
SetCameraMode(ActiveCameraMode);
UpdateLightsAndWipers(0.0f);
}

void AApexSportsCarPawn::Tick(float DeltaSeconds)
{
Super::Tick(DeltaSeconds);

UpdateSurfaceGrip();
ApplyElectronicAssists(DeltaSeconds);
UpdateCameras(DeltaSeconds);
UpdateLightsAndWipers(DeltaSeconds);
UpdateTelemetry();
}

void AApexSportsCarPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
Super::SetupPlayerInputComponent(PlayerInputComponent);

UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent);
if (!EnhancedInput)
{
return;
}

if (ThrottleAction)
{
EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Triggered, this, &AApexSportsCarPawn::OnThrottle);
EnhancedInput->BindAction(ThrottleAction, ETriggerEvent::Completed, this, &AApexSportsCarPawn::OnThrottle);
}
if (BrakeAction)
{
EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Triggered, this, &AApexSportsCarPawn::OnBrake);
EnhancedInput->BindAction(BrakeAction, ETriggerEvent::Completed, this, &AApexSportsCarPawn::OnBrake);
}
if (SteeringAction)
{
EnhancedInput->BindAction(SteeringAction, ETriggerEvent::Triggered, this, &AApexSportsCarPawn::OnSteering);
EnhancedInput->BindAction(SteeringAction, ETriggerEvent::Completed, this, &AApexSportsCarPawn::OnSteering);
}
if (HandbrakeAction)
{
EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::OnHandbrakeStarted);
EnhancedInput->BindAction(HandbrakeAction, ETriggerEvent::Completed, this, &AApexSportsCarPawn::OnHandbrakeCompleted);
}
if (LookAction)
{
EnhancedInput->BindAction(LookAction, ETriggerEvent::Triggered, this, &AApexSportsCarPawn::OnLook);
}
if (SwitchCameraAction)
{
EnhancedInput->BindAction(SwitchCameraAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::CycleCameraMode);
}
if (ShiftUpAction)
{
EnhancedInput->BindAction(ShiftUpAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::OnShiftUp);
}
if (ShiftDownAction)
{
EnhancedInput->BindAction(ShiftDownAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::OnShiftDown);
}
if (ToggleTransmissionAction)
{
EnhancedInput->BindAction(ToggleTransmissionAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::OnToggleTransmission);
}
if (ToggleHeadlightsAction)
{
EnhancedInput->BindAction(ToggleHeadlightsAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::ToggleHeadlights);
}
if (ToggleHighBeamsAction)
{
EnhancedInput->BindAction(ToggleHighBeamsAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::ToggleHighBeams);
}
if (LeftSignalAction)
{
EnhancedInput->BindAction(LeftSignalAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::OnLeftSignalPressed);
}
if (RightSignalAction)
{
EnhancedInput->BindAction(RightSignalAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::OnRightSignalPressed);
}
if (HazardSignalAction)
{
EnhancedInput->BindAction(HazardSignalAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::OnHazardSignalPressed);
}
if (CycleWipersAction)
{
EnhancedInput->BindAction(CycleWipersAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::CycleWiperLevel);
}
if (ToggleABSAction)
{
EnhancedInput->BindAction(ToggleABSAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::ToggleABS);
}
if (ToggleTCSAction)
{
EnhancedInput->BindAction(ToggleTCSAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::ToggleTCS);
}
if (ToggleESCAction)
{
EnhancedInput->BindAction(ToggleESCAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::ToggleESC);
}
if (ResetVehicleAction)
{
EnhancedInput->BindAction(ResetVehicleAction, ETriggerEvent::Started, this, &AApexSportsCarPawn::ResetVehicleUpright);
}
}

void AApexSportsCarPawn::OnThrottle(const FInputActionValue& Value)
{
RawThrottle = FMath::Clamp(Value.Get<float>(), 0.0f, 1.0f);
}

void AApexSportsCarPawn::OnBrake(const FInputActionValue& Value)
{
RawBrake = FMath::Clamp(Value.Get<float>(), 0.0f, 1.0f);
}

void AApexSportsCarPawn::OnSteering(const FInputActionValue& Value)
{
RawSteering = FMath::Clamp(Value.Get<float>(), -1.0f, 1.0f);
}

void AApexSportsCarPawn::OnHandbrakeStarted(const FInputActionValue& Value)
{
bHandbrakeHeld = true;
}

void AApexSportsCarPawn::OnHandbrakeCompleted(const FInputActionValue& Value)
{
bHandbrakeHeld = false;
}

void AApexSportsCarPawn::OnLook(const FInputActionValue& Value)
{
const FVector2D LookAxis = Value.Get<FVector2D>();
if (ActiveCameraMode == EApexCameraMode::Chase)
{
ChaseYawOffset += LookAxis.X * 2.2f;
ChasePitchOffset = FMath::Clamp(ChasePitchOffset + LookAxis.Y * 1.6f, -35.0f, 12.0f);
TimeSinceLookInput = 0.0f;
}
else if (ActiveCameraMode == EApexCameraMode::Cockpit || ActiveCameraMode == EApexCameraMode::Dashboard)
{
CockpitYawOffset = FMath::Clamp(CockpitYawOffset + LookAxis.X * 2.0f, -65.0f, 65.0f);
CockpitPitchOffset = FMath::Clamp(CockpitPitchOffset + LookAxis.Y * 1.5f, -25.0f, 25.0f);
TimeSinceLookInput = 0.0f;
}
}

void AApexSportsCarPawn::OnShiftUp()
{
if (UChaosWheeledVehicleMovementComponent* VehicleMovement = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent()))
{
if (!bAutomaticTransmission)
{
const int32 NextGear = FMath::Clamp(VehicleMovement->GetCurrentGear() + 1, -1, 7);
VehicleMovement->SetTargetGear(NextGear, true);
}
}
}

void AApexSportsCarPawn::OnShiftDown()
{
if (UChaosWheeledVehicleMovementComponent* VehicleMovement = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent()))
{
if (!bAutomaticTransmission)
{
const int32 PrevGear = FMath::Clamp(VehicleMovement->GetCurrentGear() - 1, -1, 7);
VehicleMovement->SetTargetGear(PrevGear, true);
}
}
}

void AApexSportsCarPawn::OnToggleTransmission()
{
bAutomaticTransmission = !bAutomaticTransmission;
if (UChaosWheeledVehicleMovementComponent* VehicleMovement = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent()))
{
VehicleMovement->SetUseAutomaticGears(bAutomaticTransmission);
}
}

void AApexSportsCarPawn::OnLeftSignalPressed()
{
SetTurnSignal(ActiveTurnSignal == EApexTurnSignal::Left ? EApexTurnSignal::Off : EApexTurnSignal::Left);
}

void AApexSportsCarPawn::OnRightSignalPressed()
{
SetTurnSignal(ActiveTurnSignal == EApexTurnSignal::Right ? EApexTurnSignal::Off : EApexTurnSignal::Right);
}

void AApexSportsCarPawn::OnHazardSignalPressed()
{
SetTurnSignal(ActiveTurnSignal == EApexTurnSignal::Hazard ? EApexTurnSignal::Off : EApexTurnSignal::Hazard);
}

void AApexSportsCarPawn::SetCameraMode(EApexCameraMode NewMode)
{
ActiveCameraMode = NewMode;
CockpitCamera->SetActive(NewMode == EApexCameraMode::Cockpit);
DashboardCamera->SetActive(NewMode == EApexCameraMode::Dashboard);
HoodCamera->SetActive(NewMode == EApexCameraMode::Hood);
ChaseCamera->SetActive(NewMode == EApexCameraMode::Chase);
CinematicCamera->SetActive(NewMode == EApexCameraMode::Cinematic);

OnCameraChanged.Broadcast(NewMode);
}

void AApexSportsCarPawn::CycleCameraMode()
{
const uint8 NextIndex = (static_cast<uint8>(ActiveCameraMode) + 1) % 5;
SetCameraMode(static_cast<EApexCameraMode>(NextIndex));
}

void AApexSportsCarPawn::SetRoadWetness(float NewWetness01)
{
RoadWetness = FMath::Clamp(NewWetness01, 0.0f, 1.0f);
}

void AApexSportsCarPawn::ToggleHeadlights()
{
bHeadlightsOn = !bHeadlightsOn;
if (!bHeadlightsOn)
{
bHighBeamsOn = false;
}
UpdateLightsAndWipers(0.0f);
}

void AApexSportsCarPawn::ToggleHighBeams()
{
if (!bHeadlightsOn)
{
bHeadlightsOn = true;
}
bHighBeamsOn = !bHighBeamsOn;
UpdateLightsAndWipers(0.0f);
}

void AApexSportsCarPawn::SetTurnSignal(EApexTurnSignal Signal)
{
ActiveTurnSignal = Signal;
SignalTimer = 0.0f;
bBlinkPhaseOn = (Signal != EApexTurnSignal::Off);
}

void AApexSportsCarPawn::CycleWiperLevel()
{
WiperLevel = (WiperLevel + 1) % 4;
}

void AApexSportsCarPawn::ToggleABS()
{
bABSEnabled = !bABSEnabled;
}

void AApexSportsCarPawn::ToggleTCS()
{
bTCSEnabled = !bTCSEnabled;
}

void AApexSportsCarPawn::ToggleESC()
{
bESCEnabled = !bESCEnabled;
}

void AApexSportsCarPawn::ResetVehicleUpright()
{
const FVector SafeLoc = GetActorLocation() + FVector(0.0f, 0.0f, 120.0f);
const FRotator SafeRot(0.0f, GetActorRotation().Yaw, 0.0f);
SetActorLocationAndRotation(SafeLoc, SafeRot, false, nullptr, ETeleportType::TeleportPhysics);

if (USkeletalMeshComponent* CarMesh = GetMesh())
{
CarMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
CarMesh->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
}
}

void AApexSportsCarPawn::ApplyElectronicAssists(float DeltaSeconds)
{
UChaosWheeledVehicleMovementComponent* VehicleMovement = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent());
if (!VehicleMovement)
{
return;
}

float FinalThrottle = RawThrottle;
float FinalBrake = RawBrake;
float FinalSteer = RawSteering;

bool bABSActive = false;
bool bTCSActive = false;
bool bESCActive = false;

const float ForwardSpeedMs = VehicleMovement->GetForwardSpeed() * 0.01f;
const float SpeedKmh = FMath::Abs(ForwardSpeedMs) * 3.6f;

const int32 NumWheels = VehicleMovement->GetNumWheels();
bool bAnyDriveWheelSlipping = false;
bool bAnyWheelABS = false;

for (int32 i = 0; i < NumWheels; ++i)
{
const FWheelStatus& Status = VehicleMovement->GetWheelState(i);
if (Status.bIsSlipping || Status.SlipMagnitude > 0.35f)
{
bAnyDriveWheelSlipping = true;
}
if (Status.bABSActivated || (RawBrake > 0.25f && Status.bIsSkidding))
{
bAnyWheelABS = true;
}
}

// ABS feedback & light modulation when braking hard on low grip
if (bABSEnabled && RawBrake > 0.2f && SpeedKmh > 15.0f && bAnyWheelABS)
{
bABSActive = true;
FinalBrake *= 0.86f;
}

// TCS reduces throttle cleanly when drive wheels lose traction
if (bTCSEnabled && RawThrottle > 0.2f && SpeedKmh > 8.0f && bAnyDriveWheelSlipping)
{
bTCSActive = true;
FinalThrottle *= 0.52f;
}

// ESC yaw-rate comparison (real vs steering-expected)
if (bESCEnabled && SpeedKmh > 35.0f && GetMesh())
{
const float MaxSteerRad = FMath::DegreesToRadians(36.0f * 0.55f);
const float ExpectedYawRate = (ForwardSpeedMs / FMath::Max(WheelbaseMeters, 1.0f)) * FMath::Tan(RawSteering * MaxSteerRad);
const float ActualYawRate = FMath::DegreesToRadians(GetMesh()->GetPhysicsAngularVelocityInDegrees().Z);
const float YawError = ActualYawRate - ExpectedYawRate;

if (FMath::Abs(YawError) > 0.38f)
{
bESCActive = true;
FinalThrottle *= 0.65f;
FinalSteer = FMath::Clamp(FinalSteer - FMath::Sign(YawError) * 0.22f, -1.0f, 1.0f);
}
}

VehicleMovement->SetThrottleInput(FinalThrottle);
VehicleMovement->SetBrakeInput(FinalBrake);
VehicleMovement->SetSteeringInput(FinalSteer);
VehicleMovement->SetHandbrakeInput(bHandbrakeHeld);

Telemetry.bABSActive = bABSActive;
Telemetry.bTCSActive = bTCSActive;
Telemetry.bESCActive = bESCActive;
}

void AApexSportsCarPawn::UpdateSurfaceGrip()
{
UChaosWheeledVehicleMovementComponent* VehicleMovement = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent());
if (!VehicleMovement)
{
return;
}

const int32 NumWheels = VehicleMovement->GetNumWheels();
float SumGrip = 0.0f;
int32 ContactCount = 0;
EApexDriveSurface DominantSurface = Telemetry.CurrentSurface;

for (int32 i = 0; i < NumWheels; ++i)
{
const FWheelStatus& Status = VehicleMovement->GetWheelState(i);
const EApexDriveSurface Surface = ClassifySurface(Status.PhysMaterial.Get());
const float SurfaceGrip = GetSurfaceBaseGripMultiplier(Surface);
const float BaseFriction = (i < 2) ? BaseFrontFriction : BaseRearFriction;

VehicleMovement->SetWheelFrictionMultiplier(i, BaseFriction * SurfaceGrip);

if (Status.bInContact)
{
SumGrip += SurfaceGrip;
++ContactCount;
DominantSurface = Surface;
}
}

Telemetry.GripMultiplier = (ContactCount > 0) ? (SumGrip / ContactCount) : 1.0f;
if (DominantSurface != Telemetry.CurrentSurface)
{
Telemetry.CurrentSurface = DominantSurface;
OnSurfaceChanged.Broadcast(DominantSurface);
}
}

EApexDriveSurface AApexSportsCarPawn::ClassifySurface(const UPhysicalMaterial* PhysMat) const
{
if (!PhysMat)
{
return (RoadWetness > 0.35f) ? EApexDriveSurface::WetAsphalt : EApexDriveSurface::DryAsphalt;
}

const FString Name = PhysMat->GetName().ToLower();
if (Name.Contains(TEXT("puddle")) || Name.Contains(TEXT("water")))
{
return EApexDriveSurface::Puddle;
}
if (Name.Contains(TEXT("cobble")))
{
return EApexDriveSurface::Cobblestone;
}
if (Name.Contains(TEXT("gravel")) || Name.Contains(TEXT("dirt")))
{
return EApexDriveSurface::Gravel;
}
if (Name.Contains(TEXT("grass")) || Name.Contains(TEXT("mud")))
{
return EApexDriveSurface::Grass;
}
return (RoadWetness > 0.35f) ? EApexDriveSurface::WetAsphalt : EApexDriveSurface::DryAsphalt;
}

float AApexSportsCarPawn::GetSurfaceBaseGripMultiplier(EApexDriveSurface Surface) const
{
switch (Surface)
{
case EApexDriveSurface::DryAsphalt:
return FMath::Lerp(1.00f, 0.74f, RoadWetness);
case EApexDriveSurface::WetAsphalt:
return FMath::Lerp(0.86f, 0.68f, RoadWetness);
case EApexDriveSurface::Puddle:
return 0.45f;
case EApexDriveSurface::Cobblestone:
return FMath::Lerp(0.82f, 0.60f, RoadWetness);
case EApexDriveSurface::Gravel:
return 0.60f;
case EApexDriveSurface::Grass:
return 0.42f;
default:
return 1.00f;
}
}

void AApexSportsCarPawn::UpdateCameras(float DeltaSeconds)
{
UChaosWheeledVehicleMovementComponent* VehicleMovement = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent());
const float SpeedKmh = VehicleMovement ? (FMath::Abs(VehicleMovement->GetForwardSpeed()) * 0.036f) : 0.0f;
const float SpeedAlpha = FMath::Clamp(SpeedKmh / 240.0f, 0.0f, 1.0f);

// Smooth camera auto-recenter when idle
TimeSinceLookInput += DeltaSeconds;
if (TimeSinceLookInput > 2.0f)
{
ChaseYawOffset = FMath::FInterpTo(ChaseYawOffset, 0.0f, DeltaSeconds, 3.0f);
ChasePitchOffset = FMath::FInterpTo(ChasePitchOffset, -10.0f, DeltaSeconds, 3.0f);
CockpitYawOffset = FMath::FInterpTo(CockpitYawOffset, 0.0f, DeltaSeconds, 4.0f);
CockpitPitchOffset = FMath::FInterpTo(CockpitPitchOffset, 0.0f, DeltaSeconds, 4.0f);
}

// Dynamic FOV & chase rotation
ChaseSpringArm->SetRelativeRotation(FRotator(ChasePitchOffset, ChaseYawOffset, 0.0f));
ChaseCamera->SetFieldOfView(FMath::Lerp(78.0f, 92.0f, SpeedAlpha));

// Cinematic exterior orbit
if (ActiveCameraMode == EApexCameraMode::Cinematic)
{
CinematicAngle = FMath::Fmod(CinematicAngle + DeltaSeconds * 16.0f, 360.0f);
CinematicSpringArm->SetRelativeRotation(FRotator(-8.0f, CinematicAngle, 0.0f));
}

// Subtle cockpit vibration + acceleration head sway
const FVector LocalVel = GetActorTransform().InverseTransformVectorNoScale(GetVelocity());
const FVector LocalAccel = (DeltaSeconds > KINDA_SMALL_NUMBER) ? (LocalVel - PreviousLocalVelocity) / DeltaSeconds : FVector::ZeroVector;
PreviousLocalVelocity = LocalVel;

const float LongOffset = FMath::Clamp(-LocalAccel.X * 0.0025f, -3.5f, 3.5f);
const float LatOffset = FMath::Clamp(-LocalAccel.Y * 0.0020f, -2.5f, 2.5f);
const float WorldTime = GetWorld() ? GetWorld()->GetTimeSeconds() : 0.0f;
const float VibAmp = FMath::Lerp(0.08f, 0.48f, SpeedAlpha);
const float VibZ = FMath::Sin(WorldTime * 42.0f) * VibAmp;

CockpitCamera->SetRelativeLocation(BaseCockpitRelativeLoc + FVector(LongOffset, LatOffset, VibZ));
CockpitCamera->SetRelativeRotation(FRotator(CockpitPitchOffset, CockpitYawOffset, 0.0f));
DashboardCamera->SetRelativeLocation(BaseDashboardRelativeLoc + FVector(LongOffset * 0.5f, 0.0f, VibZ * 0.6f));
DashboardCamera->SetRelativeRotation(FRotator(CockpitPitchOffset, CockpitYawOffset, 0.0f));
}

void AApexSportsCarPawn::UpdateLightsAndWipers(float DeltaSeconds)
{
// Headlights
if (LeftHeadlight && RightHeadlight)
{
const float Intensity = bHighBeamsOn ? 65000.0f : 26000.0f;
const float Radius = bHighBeamsOn ? 14000.0f : 6500.0f;
const float OuterAngle = bHighBeamsOn ? 38.0f : 32.0f;

LeftHeadlight->SetVisibility(bHeadlightsOn);
RightHeadlight->SetVisibility(bHeadlightsOn);
LeftHeadlight->SetIntensity(Intensity);
RightHeadlight->SetIntensity(Intensity);
LeftHeadlight->SetAttenuationRadius(Radius);
RightHeadlight->SetAttenuationRadius(Radius);
LeftHeadlight->SetOuterConeAngle(OuterAngle);
RightHeadlight->SetOuterConeAngle(OuterAngle);
}

if (DashboardGlowLight)
{
DashboardGlowLight->SetVisibility(bHeadlightsOn);
}

// Turn signals (~1.4 Hz)
if (ActiveTurnSignal != EApexTurnSignal::Off)
{
SignalTimer += DeltaSeconds;
if (SignalTimer >= 0.36f)
{
SignalTimer = 0.0f;
bBlinkPhaseOn = !bBlinkPhaseOn;
}
}
else
{
bBlinkPhaseOn = false;
}

// Windshield wiper sweep angle (0 to 105 deg)
if (WiperLevel > 0)
{
float CycleDuration = 2.6f; // Intermittent
if (WiperLevel == 2) CycleDuration = 1.25f; // Low
else if (WiperLevel == 3) CycleDuration = 0.72f; // High

WiperTimer = FMath::Fmod(WiperTimer + DeltaSeconds, CycleDuration);
const float Phase = WiperTimer / CycleDuration;

if (WiperLevel == 1 && Phase > 0.42f)
{
WiperAngleDeg = 0.0f;
}
else
{
const float SweepPhase = (WiperLevel == 1) ? (Phase / 0.42f) : Phase;
WiperAngleDeg = FMath::Sin(SweepPhase * PI) * 105.0f;
}
}
else
{
WiperTimer = 0.0f;
WiperAngleDeg = FMath::FInterpTo(WiperAngleDeg, 0.0f, DeltaSeconds, 6.0f);
}
}

void AApexSportsCarPawn::UpdateTelemetry()
{
if (UChaosWheeledVehicleMovementComponent* VehicleMovement = Cast<UChaosWheeledVehicleMovementComponent>(GetVehicleMovementComponent()))
{
Telemetry.SpeedKmh = FMath::Abs(VehicleMovement->GetForwardSpeed()) * 0.036f;
Telemetry.RPM = VehicleMovement->GetEngineRotationSpeed();
Telemetry.MaxRPM = VehicleMovement->GetEngineMaxRotationSpeed();
Telemetry.Gear = VehicleMovement->GetCurrentGear();
}

Telemetry.bAutomaticTransmission = bAutomaticTransmission;
Telemetry.ThrottleInput = RawThrottle;
Telemetry.BrakeInput = RawBrake;
Telemetry.SteeringInput = RawSteering;
Telemetry.RoadWetness = RoadWetness;
Telemetry.bHeadlightsOn = bHeadlightsOn;
Telemetry.bHighBeamsOn = bHighBeamsOn;
Telemetry.bBrakeLightsOn = (RawBrake > 0.05f || bHandbrakeHeld);
Telemetry.bTurnSignalBlinkOn = bBlinkPhaseOn;
Telemetry.TurnSignal = ActiveTurnSignal;
Telemetry.WiperLevel = WiperLevel;
Telemetry.WiperAngleDeg = WiperAngleDeg;
Telemetry.ActiveCamera = ActiveCameraMode;

OnTelemetryUpdated.Broadcast(Telemetry);
}