#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "World/ApexWorldTypes.h"
#include "ApexRoadSplineActor.generated.h"

class USplineComponent;
class USplineMeshComponent;
class UInstancedStaticMeshComponent;
class UStaticMesh;
class UMaterialInterface;
class UPhysicalMaterial;

UCLASS()
class APEXDRIVE_API AApexRoadSplineActor : public AActor
{
GENERATED_BODY()

public:
AApexRoadSplineActor();

virtual void OnConstruction(const FTransform& Transform) override;
virtual void BeginPlay() override;
virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

UFUNCTION(CallInEditor, BlueprintCallable, Category = "Apex|Road")
void RebuildRoad();

UFUNCTION(BlueprintPure, Category = "Apex|Road")
USplineComponent* GetRoadSpline() const { return RoadSpline; }

UFUNCTION(BlueprintPure, Category = "Apex|Road")
float GetSpeedLimitKmh() const { return SpeedLimitKmh; }

UFUNCTION(BlueprintPure, Category = "Apex|Road")
int32 GetLaneCount() const { return LaneCount; }

UFUNCTION(BlueprintPure, Category = "Apex|Road")
const TArray<FTransform>& GetStreetlightWorldTransforms() const { return StreetlightWorldTransforms; }

protected:
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Road")
TObjectPtr<USplineComponent> RoadSpline;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Road")
TObjectPtr<UInstancedStaticMeshComponent> GuardrailISM;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Road")
TObjectPtr<UInstancedStaticMeshComponent> StreetlightISM;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Metadata")
EApexRoadClass RoadClass = EApexRoadClass::CountryRoad;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Metadata")
int32 LaneCount = 2;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Metadata")
float SpeedLimitKmh = 90.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Metadata")
bool bIsOneWay = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Geometry")
TObjectPtr<UStaticMesh> RoadSegmentMesh;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Geometry")
TObjectPtr<UMaterialInterface> RoadMaterialOverride;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Geometry")
TObjectPtr<UPhysicalMaterial> RoadPhysicalMaterial;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Geometry", meta = (ClampMin = "100.0"))
float SegmentLengthCm = 600.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Geometry")
FVector2D RoadScale = FVector2D(1.0f, 1.0f);

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props")
bool bGenerateLeftGuardrail = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props")
bool bGenerateRightGuardrail = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props")
TObjectPtr<UStaticMesh> GuardrailMesh;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props", meta = (ClampMin = "100.0"))
float GuardrailSpacingCm = 400.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props")
float GuardrailEdgeOffsetCm = 350.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props")
bool bGenerateStreetlights = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props")
bool bAlternateStreetlightSides = true;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props")
TObjectPtr<UStaticMesh> StreetlightMesh;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props", meta = (ClampMin = "400.0"))
float StreetlightSpacingCm = 2400.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Props")
float StreetlightEdgeOffsetCm = 410.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Optimization")
int32 PropStartCullDistance = 18000;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Road|Optimization")
int32 PropEndCullDistance = 28000;

UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Apex|Road|Lights")
TArray<FTransform> StreetlightWorldTransforms;

private:
void ClearGeneratedSplineMeshes();

UPROPERTY()
TArray<TObjectPtr<USplineMeshComponent>> GeneratedSplineMeshes;
};