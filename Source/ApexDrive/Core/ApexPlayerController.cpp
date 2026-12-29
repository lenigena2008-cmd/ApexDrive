#include "Core/ApexPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "InputMappingContext.h"
#include "Engine/LocalPlayer.h"

void AApexPlayerController::BeginPlay()
{
Super::BeginPlay();

if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
{
if (DefaultDrivingMappingContext)
{
InputSubsystem->AddMappingContext(DefaultDrivingMappingContext, 0);
}
}
}