#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Weather/ApexWeatherTypes.h"
#include "ApexMainMenuWidget.generated.h"

UCLASS(Abstract)
class APEXDRIVE_API UApexMainMenuWidget : public UUserWidget
{
GENERATED_BODY()

public:
UFUNCTION(BlueprintCallable, Category = "Apex|Menu")
void SelectWeatherAndTime(EApexWeatherPreset Weather, EApexTimePreset TimePreset);

UFUNCTION(BlueprintCallable, Category = "Apex|Menu")
void StartDriving(FName TargetLevelName);

UFUNCTION(BlueprintCallable, Category = "Apex|Menu")
void ResumeDriving();

UFUNCTION(BlueprintCallable, Category = "Apex|Menu")
void QuitGameApp();
};