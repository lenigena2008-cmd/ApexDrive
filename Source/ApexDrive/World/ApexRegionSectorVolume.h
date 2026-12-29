#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "World/ApexWorldTypes.h"
#include "ApexRegionSectorVolume.generated.h"

class UBoxComponent;

UCLASS()
class APEXDRIVE_API AApexRegionSectorVolume : public AActor
{
GENERATED_BODY()

public:
AApexRegionSectorVolume();

protected:
virtual void BeginPlay() override;

UFUNCTION()
void OnSectorBeginOverlap(
UPrimitiveComponent* OverlappedComponent,
AActor* OtherActor,
UPrimitiveComponent* OtherComp,
int32 OtherBodyIndex,
bool bFromSweep,
const FHitResult& SweepResult);

UFUNCTION()
void OnSectorEndOverlap(
UPrimitiveComponent* OverlappedComponent,
AActor* OtherActor,
UPrimitiveComponent* OtherComp,
int32 OtherBodyIndex);

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|World")
TObjectPtr<UBoxComponent> SectorBounds;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|World")
FApexSectorDescriptor SectorDescriptor;
};