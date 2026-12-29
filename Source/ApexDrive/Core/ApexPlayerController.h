#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ApexPlayerController.generated.h"

class UInputMappingContext;

UCLASS()
class APEXDRIVE_API AApexPlayerController : public APlayerController
{
GENERATED_BODY()

protected:
virtual void BeginPlay() override;

UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Apex|Input")
TObjectPtr<UInputMappingContext> DefaultDrivingMappingContext;
};