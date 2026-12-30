#pragma once

#include "CoreMinimal.h"
#include "ApexTrafficTypes.generated.h"

UENUM(BlueprintType)
enum class EApexTrafficLightState : uint8
{
Red    UMETA(DisplayName = "Red"),
Yellow UMETA(DisplayName = "Yellow"),
Green  UMETA(DisplayName = "Green")
};

UENUM(BlueprintType)
enum class EApexTrafficDensity : uint8
{
Off    UMETA(DisplayName = "Off"),
Low    UMETA(DisplayName = "Low (6 cars)"),
Medium UMETA(DisplayName = "Medium (12 cars)"),
High   UMETA(DisplayName = "High (20 cars)")
};