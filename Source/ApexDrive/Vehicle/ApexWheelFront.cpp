#include "Vehicle/ApexWheelFront.h"

UApexWheelFront::UApexWheelFront()
{
AxleType = EAxleType::Front;
WheelRadius = 35.0f;
WheelWidth = 25.5f;
WheelMass = 21.0f;
CorneringStiffness = 1250.0f;
FrictionForceMultiplier = 3.25f;
SideSlipModifier = 1.0f;
SlipThreshold = 20.0f;
SkidThreshold = 20.0f;

bAffectedBySteering = true;
MaxSteerAngle = 36.0f;

bAffectedByBrake = true;
bAffectedByHandbrake = false;
MaxBrakeTorque = 4800.0f;
MaxHandBrakeTorque = 0.0f;

bAffectedByEngine = true;
bABSEnabled = true;
bTractionControlEnabled = true;

SuspensionMaxRaise = 8.0f;
SuspensionMaxDrop = 10.0f;
SpringRate = 290.0f;
SpringPreload = 125.0f;
SuspensionDampingRatio = 0.58f;

SweepShape = ESweepShape::Spherecast;
SweepType = ESweepType::SimpleSweep;
}