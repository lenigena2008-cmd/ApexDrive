#include "UI/ApexHUDWidget.h"
#include "Vehicle/ApexSportsCarPawn.h"
#include "World/ApexWorldManagerSubsystem.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/Widget.h"

void UApexHUDWidget::NativeConstruct()
{
Super::NativeConstruct();

if (AApexSportsCarPawn* Car = Cast<AApexSportsCarPawn>(GetOwningPlayerPawn()))
{
BoundCar = Car;
Car->OnTelemetryUpdated.AddDynamic(this, &UApexHUDWidget::HandleTelemetryUpdated);
HandleTelemetryUpdated(Car->GetTelemetry());
}

if (UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
WorldMgr->OnSectorChanged.AddDynamic(this, &UApexHUDWidget::HandleSectorChanged);
HandleSectorChanged(WorldMgr->GetActiveSector());
}
}

void UApexHUDWidget::NativeDestruct()
{
if (AApexSportsCarPawn* Car = BoundCar.Get())
{
Car->OnTelemetryUpdated.RemoveDynamic(this, &UApexHUDWidget::HandleTelemetryUpdated);
}
if (UApexWorldManagerSubsystem* WorldMgr = UApexWorldManagerSubsystem::Get(this))
{
WorldMgr->OnSectorChanged.RemoveDynamic(this, &UApexHUDWidget::HandleSectorChanged);
}
Super::NativeDestruct();
}

void UApexHUDWidget::HandleTelemetryUpdated(const FApexVehicleTelemetry& Telemetry)
{
if (SpeedText)
{
SpeedText->SetText(FText::AsNumber(FMath::RoundToInt(Telemetry.SpeedKmh)));
}

if (GearText)
{
if (Telemetry.Gear < 0)
{
GearText->SetText(FText::FromString(TEXT("R")));
}
else if (Telemetry.Gear == 0)
{
GearText->SetText(FText::FromString(TEXT("N")));
}
else
{
GearText->SetText(FText::AsNumber(Telemetry.Gear));
}
}

if (RPMBar)
{
RPMBar->SetPercent(FMath::Clamp(Telemetry.RPM / FMath::Max(Telemetry.MaxRPM, 1000.0f), 0.0f, 1.0f));
}

auto SetVisibleFlag = [](UWidget* Widget, bool bVisible)
{
if (Widget)
{
Widget->SetVisibility(bVisible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
}
};

const bool bLeftBlink = Telemetry.bTurnSignalBlinkOn &&
(Telemetry.TurnSignal == EApexTurnSignal::Left || Telemetry.TurnSignal == EApexTurnSignal::Hazard);
const bool bRightBlink = Telemetry.bTurnSignalBlinkOn &&
(Telemetry.TurnSignal == EApexTurnSignal::Right || Telemetry.TurnSignal == EApexTurnSignal::Hazard);

SetVisibleFlag(ABSIndicator, Telemetry.bABSActive);
SetVisibleFlag(TCSIndicator, Telemetry.bTCSActive);
SetVisibleFlag(ESCIndicator, Telemetry.bESCActive);
SetVisibleFlag(HeadlightIndicator, Telemetry.bHeadlightsOn);
SetVisibleFlag(LeftSignalIndicator, bLeftBlink);
SetVisibleFlag(RightSignalIndicator, bRightBlink);

BP_OnTelemetryUpdated(Telemetry);
}

void UApexHUDWidget::HandleSectorChanged(const FApexSectorDescriptor& NewSector)
{
if (SectorNameText)
{
SectorNameText->SetText(NewSector.SectorDisplayName);
}
if (SpeedLimitText)
{
SpeedLimitText->SetText(FText::AsNumber(FMath::RoundToInt(NewSector.SpeedLimitKmh)));
}

BP_OnSectorChanged(NewSector);
}