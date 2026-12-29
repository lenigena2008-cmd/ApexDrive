#include "Core/ApexGameMode.h"
#include "Core/ApexPlayerController.h"
#include "Vehicle/ApexSportsCarPawn.h"

AApexGameMode::AApexGameMode()
{
DefaultPawnClass = AApexSportsCarPawn::StaticClass();
PlayerControllerClass = AApexPlayerController::StaticClass();
}