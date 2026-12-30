#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Vehicle/ApexVehicleTypes.h"
#include "World/ApexWorldTypes.h"
#include "ApexHUDWidget.generated.h"

class UTextBlock;
class UProgressBar;
class UWidget;

UCLASS(Abstract)
class APEXDRIVE_API UApexHUDWidget : public UUserWidget
{
GENERATED_BODY()

protected:
virtual void NativeConstruct() override;
virtual void NativeDestruct() override;

UFUNCTION()
void HandleTelemetryUpdated(const FApexVehicleTelemetry& Telemetry);

UFUNCTION()
void HandleSectorChanged(const FApexSectorDescriptor& NewSector);

UFUNCTION(BlueprintImplementableEvent, Category = "Apex|HUD")
void BP_OnTelemetryUpdated(const FApexVehicleTelemetry& Telemetry);

UFUNCTION(BlueprintImplementableEvent, Category = "Apex|HUD")
void BP_OnSectorChanged(const FApexSectorDescriptor& NewSector);

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UTextBlock> SpeedText;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UTextBlock> GearText;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UProgressBar> RPMBar;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UTextBlock> SectorNameText;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UTextBlock> SpeedLimitText;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UWidget> ABSIndicator;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UWidget> TCSIndicator;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UWidget> ESCIndicator;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UWidget> HeadlightIndicator;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UWidget> LeftSignalIndicator;

UPROPERTY(meta = (BindWidgetOptional))
TObjectPtr<UWidget> RightSignalIndicator;

private:
TWeakObjectPtr<class AApexSportsCarPawn> BoundCar;
};