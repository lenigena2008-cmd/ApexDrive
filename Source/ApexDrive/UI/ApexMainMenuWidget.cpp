#include "UI/ApexMainMenuWidget.h"
#include "Core/ApexGameInstance.h"
#include "Weather/ApexWeatherDirectorActor.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"

void UApexMainMenuWidget::SelectWeatherAndTime(EApexWeatherPreset Weather, EApexTimePreset TimePreset)
{
if (UApexGameInstance* GI = GetGameInstance<UApexGameInstance>())
{
GI->SetPendingWeatherAndTime(Weather, TimePreset);
}

if (AApexWeatherDirectorActor* WeatherDir = Cast<AApexWeatherDirectorActor>(UGameplayStatics::GetActorOfClass(this, AApexWeatherDirectorActor::StaticClass())))
{
WeatherDir->SetWeatherPreset(Weather, true);
WeatherDir->SetTimePreset(TimePreset);
}
}

void UApexMainMenuWidget::StartDriving(FName TargetLevelName)
{
if (APlayerController* PC = GetOwningPlayer())
{
PC->SetInputMode(FInputModeGameOnly());
PC->bShowMouseCursor = false;
}

if (TargetLevelName != NAME_None)
{
UGameplayStatics::OpenLevel(this, TargetLevelName);
}
else
{
RemoveFromParent();
}
}

void UApexMainMenuWidget::ResumeDriving()
{
if (APlayerController* PC = GetOwningPlayer())
{
PC->SetInputMode(FInputModeGameOnly());
PC->bShowMouseCursor = false;
}
RemoveFromParent();
}

void UApexMainMenuWidget::QuitGameApp()
{
UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}