#pragma once

#include "CoreMinimal.h"
#include "ApexWorldTypes.generated.h"

UENUM(BlueprintType)
enum class EApexRegionSector : uint8
{
Countryside   UMETA(DisplayName = "Countryside"),
MountainPass  UMETA(DisplayName = "Mountain Pass"),
VillageUrban  UMETA(DisplayName = "Village / Urban"),
Highway       UMETA(DisplayName = "Highway")
};

UENUM(BlueprintType)
enum class EApexRoadClass : uint8
{
CountryRoad   UMETA(DisplayName = "Country Road (2-lane)"),
MountainRoad  UMETA(DisplayName = "Mountain Road (Hairpins)"),
UrbanStreet   UMETA(DisplayName = "Urban Street"),
Highway       UMETA(DisplayName = "Highway (4-lane)")
};

USTRUCT(BlueprintType)
struct FApexSectorDescriptor
{
GENERATED_BODY()

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|World")
FText SectorDisplayName = FText::FromString(TEXT("Val d'Ardenne"));

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|World")
EApexRegionSector SectorType = EApexRegionSector::Countryside;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|World")
float SpeedLimitKmh = 90.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|World")
bool bHasStreetlights = false;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|World")
bool bIsTunnelZone = false;
};