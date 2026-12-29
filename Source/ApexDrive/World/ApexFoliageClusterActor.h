#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ApexFoliageClusterActor.generated.h"

class UBoxComponent;
class UHierarchicalInstancedStaticMeshComponent;
class UStaticMesh;

UCLASS()
class APEXDRIVE_API AApexFoliageClusterActor : public AActor
{
GENERATED_BODY()

public:
AApexFoliageClusterActor();

virtual void BeginPlay() override;

UFUNCTION(CallInEditor, BlueprintCallable, Category = "Apex|Foliage")
void RegenerateInstances();

UFUNCTION(CallInEditor, BlueprintCallable, Category = "Apex|Foliage")
void ClearInstances();

protected:
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Foliage")
TObjectPtr<UBoxComponent> ScatterBounds;

UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Apex|Foliage")
TObjectPtr<UHierarchicalInstancedStaticMeshComponent> FoliageHISM;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Asset")
TObjectPtr<UStaticMesh> FoliageMesh;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Asset")
bool bEnableCollision = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Asset")
bool bCastShadows = true;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Placement", meta = (ClampMin = "1", ClampMax = "5000"))
int32 TargetInstanceCount = 250;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Placement")
int32 RandomSeed = 1337;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Placement", meta = (ClampMin = "0.0", ClampMax = "89.0"))
float MaxSlopeAngleDeg = 32.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Placement", meta = (ClampMin = "0.1"))
float MinScale = 0.85f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Placement", meta = (ClampMin = "0.1"))
float MaxScale = 1.25f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Placement")
float VerticalSinkCm = 8.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Placement")
bool bAlignToSurfaceNormal = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Placement", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float NormalAlignStrength = 0.35f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Optimization")
int32 StartCullDistance = 12000;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Foliage|Optimization")
int32 EndCullDistance = 24000;
};