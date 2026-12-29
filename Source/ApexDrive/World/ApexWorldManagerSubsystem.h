#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "World/ApexWorldTypes.h"
#include "ApexWorldManagerSubsystem.generated.h"

class AApexRoadSplineActor;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnApexSectorChanged, const FApexSectorDescriptor&, NewSector);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnApexTunnelStateChanged, bool, bInTunnel);

UCLASS()
class APEXDRIVE_API UApexWorldManagerSubsystem : public UWorldSubsystem
{
GENERATED_BODY()

public:
static UApexWorldManagerSubsystem* Get(const UObject* WorldContextObject);

virtual void Initialize(FSubsystemCollectionBase& Collection) override;
virtual void Deinitialize() override;

UFUNCTION(BlueprintCallable, Category = "Apex|World")
void SetActiveSector(const FApexSectorDescriptor& NewSector);

UFUNCTION(BlueprintPure, Category = "Apex|World")
const FApexSectorDescriptor& GetActiveSector() const { return CurrentSector; }

UFUNCTION(BlueprintCallable, Category = "Apex|World")
void SetPlayerInTunnel(bool bInTunnel);

UFUNCTION(BlueprintPure, Category = "Apex|World")
bool IsPlayerInTunnel() const { return bPlayerInTunnel; }

UFUNCTION(BlueprintPure, Category = "Apex|World")
float GetRecommendedCullDistanceScale() const;

void RegisterRoadActor(AApexRoadSplineActor* RoadActor);
void UnregisterRoadActor(AApexRoadSplineActor* RoadActor);

UFUNCTION(BlueprintPure, Category = "Apex|World")
TArray<AApexRoadSplineActor*> GetRegisteredRoads() const;

UPROPERTY(BlueprintAssignable, Category = "Apex|World")
FOnApexSectorChanged OnSectorChanged;

UPROPERTY(BlueprintAssignable, Category = "Apex|World")
FOnApexTunnelStateChanged OnTunnelStateChanged;

private:
FApexSectorDescriptor CurrentSector;
bool bPlayerInTunnel = false;
int32 TunnelOverlapCount = 0;

TArray<TWeakObjectPtr<AApexRoadSplineActor>> RegisteredRoads;
};