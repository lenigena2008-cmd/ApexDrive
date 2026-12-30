#include "Core/ApexGameMode.h"
#include "Core/ApexPlayerController.h"
#include "Vehicle/ApexSportsCarPawn.h"
#include "UI/ApexHUD.h"

AApexGameMode::AApexGameMode()
{
DefaultPawnClass = AApexSportsCarPawn::StaticClass();
PlayerControllerClass = AApexPlayerController::StaticClass();
HUDClass = AApexHUD::StaticClass();
}