#include "Vehicle/ApexWheelRear.h"

UApexWheelRear::UApexWheelRear()
{
AxleType = EAxleType::Rear;
WheelRadius = 36.0f;
WheelWidth = 30.5f;
WheelMass = 24.0f;
CorneringStiffness = 1400.0f;
FrictionForceMultiplier = 3.45f;
SideSlipModifier = 1.0f;
SlipThreshold = 22.0f;
SkidThreshold = 22.0f;

bAffectedBySteering = false;
MaxSteerAngle = 0.0f;

bAffectedByBrake = true;
bAffectedByHandbrake = true;
MaxBrakeTorque = 4000.0f;
MaxHandBrakeTorque = 6500.0f;

bAffectedByEngine = true;
bABSEnabled = true;
bTractionControlEnabled = true;

SuspensionMaxRaise = 8.0f;
SuspensionMaxDrop = 10.0f;
SpringRate = 310.0f;
SpringPreload = 135.0f;
SuspensionDampingRatio = 0.60f;

SweepShape = ESweepShape::Spherecast;
SweepType = ESweepType::SimpleSweep;
}