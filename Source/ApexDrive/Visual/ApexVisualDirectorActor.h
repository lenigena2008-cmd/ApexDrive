#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "Visual/ApexVisualTypes.h"
#include "ApexVisualDirectorActor.generated.h"

class USceneComponent;
class UPostProcessComponent;
class UMaterialParameterCollection;
class USpotLightComponent;

UCLASS()
class APEXDRIVE_API AApexVisualDirectorActor : public AActor
{
GENERATED_BODY()

public:
AApexVisualDirectorActor();

virtual void OnConstruction(const FTransform& Transform) override;
virtual void BeginPlay() override;
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

UFUNCTION(BlueprintCallable, Category = "Apex|Visual")
void ApplyEnvironmentVisualParams(const FApexEnvironmentVisualParams& NewParams);

UFUNCTION(BlueprintCallable, Category = "Apex|Visual")
void SetRoadWetnessVisuals(float Wetness01);

UFUNCTION(BlueprintCallable, Category = "Apex|Visual")
void SetNightFactor(float NewNightFactor01);

UFUNCTION(BlueprintPure, Category = "Apex|Visual")
const FApexEnvironmentVisualParams& GetEnvironmentVisualParams() const { return CurrentParams; }

protected:
void ConfigurePhotorealisticPostProcess();
void PushMPCParameters();
void InitializeStreetlightPool();
void UpdateStreetlightPool();
int32 ResolveActiveStreetlightBudget() const;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Visual")
TObjectPtr<USceneComponent> SceneRoot;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Visual")
TObjectPtr<UPostProcessComponent> GlobalPostProcess;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Materials")
TObjectPtr<UMaterialParameterCollection> EnvironmentMPC;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|State")
FApexEnvironmentVisualParams CurrentParams;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Streetlights")
bool bEnablePooledStreetlights = true;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Streetlights")
bool bAutoScaleStreetlightsWithPreset = true;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Streetlights", meta = (ClampMin = "1", ClampMax = "32"))
int32 MaxActiveStreetlights = 12;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Streetlights", meta = (ClampMin = "0.05", ClampMax = "2.0"))
float StreetlightUpdateInterval = 0.25f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Streetlights")
float StreetlightBulbHeightCm = 620.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Streetlights")
float StreetlightMaxDistanceCm = 16000.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Streetlights")
float StreetlightPeakLumens = 11000.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual|Streetlights")
FLinearColor StreetlightColor = FLinearColor(1.0f, 0.78f, 0.52f, 1.0f);

private:
UPROPERTY(Transient)
TArray<TObjectPtr<USpotLightComponent>> StreetlightPool;

FTimerHandle StreetlightUpdateTimerHandle;
};