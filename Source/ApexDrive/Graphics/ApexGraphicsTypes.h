#pragma once

#include "CoreMinimal.h"
#include "ApexGraphicsTypes.generated.h"

UENUM(BlueprintType)
enum class EApexGraphicsPreset : uint8
{
Performance     UMETA(DisplayName = "Performance"),
UltraRealistic  UMETA(DisplayName = "Ultra Realistic (RTX 5060 Ti 8GB)"),
ExtremeQuality  UMETA(DisplayName = "Extreme Quality")
};

UENUM(BlueprintType)
enum class EApexDLSSMode : uint8
{
Off             UMETA(DisplayName = "Off (TSR)"),
Performance     UMETA(DisplayName = "DLSS Performance"),
Balanced        UMETA(DisplayName = "DLSS Balanced"),
Quality         UMETA(DisplayName = "DLSS Quality")
};

UENUM(BlueprintType)
enum class EApexReflexMode : uint8
{
Off             UMETA(DisplayName = "Off"),
On              UMETA(DisplayName = "On"),
OnPlusBoost     UMETA(DisplayName = "On + Boost")
};