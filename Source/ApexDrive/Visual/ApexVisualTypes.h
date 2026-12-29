#pragma once

#include "CoreMinimal.h"
#include "ApexVisualTypes.generated.h"

UENUM(BlueprintType)
enum class EApexCarPaintFinish : uint8
{
Metallic    UMETA(DisplayName = "Metallic Clear Coat"),
Pearl       UMETA(DisplayName = "Pearl Clear Coat"),
Satin       UMETA(DisplayName = "Satin Metallic"),
SolidGloss  UMETA(DisplayName = "Solid Gloss")
};

USTRUCT(BlueprintType)
struct FApexCarPaintConfig
{
GENERATED_BODY()

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual")
FLinearColor BaseColor = FLinearColor(0.055f, 0.11f, 0.21f, 1.0f);

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float Metallic = 0.88f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.02", ClampMax = "1.0"))
float Roughness = 0.22f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float ClearCoat = 1.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.01", ClampMax = "0.5"))
float ClearCoatRoughness = 0.04f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float FlakeIntensity = 0.35f;
};

USTRUCT(BlueprintType)
struct FApexEnvironmentVisualParams
{
GENERATED_BODY()

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float RoadWetness = 0.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float PuddleCoverage = 0.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float AsphaltDarkening = 0.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float RainRippleStrength = 0.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.0", ClampMax = "1.0"))
float NightFactor = 0.0f;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Visual", meta = (ClampMin = "0.0", ClampMax = "40.0"))
float StreetlightEmissive = 0.0f;
};