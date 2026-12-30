#include "UI/ApexHUD.h"
#include "UI/ApexHUDWidget.h"
#include "Blueprint/UserWidget.h"

void AApexHUD::BeginPlay()
{
Super::BeginPlay();

if (HUDWidgetClass && GetOwningPlayerController())
{
ActiveHUDWidget = CreateWidget<UApexHUDWidget>(GetOwningPlayerController(), HUDWidgetClass);
if (ActiveHUDWidget)
{
ActiveHUDWidget->AddToViewport();
}
}
}