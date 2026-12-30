#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ApexHUD.generated.h"

class UApexHUDWidget;

UCLASS()
class APEXDRIVE_API AApexHUD : public AHUD
{
GENERATED_BODY()

protected:
virtual void BeginPlay() override;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|HUD")
TSubclassOf<UApexHUDWidget> HUDWidgetClass;

private:
UPROPERTY(Transient)
TObjectPtr<UApexHUDWidget> ActiveHUDWidget;
};