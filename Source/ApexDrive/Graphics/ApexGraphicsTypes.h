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

USTRUCT(BlueprintType)
struct FApexNVIDIACapabilities
{
GENERATED_BODY()

UPROPERTY(BlueprintReadOnly, Category = "Apex|NVIDIA")
bool bDLSSPluginEnabled = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|NVIDIA")
bool bStreamlinePluginEnabled = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|NVIDIA")
bool bDLSSCVarAvailable = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|NVIDIA")
bool bFrameGenCVarAvailable = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|NVIDIA")
bool bReflexCVarAvailable = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|NVIDIA")
FString GPUAdapterName = TEXT("Unknown");

UPROPERTY(BlueprintReadOnly, Category = "Apex|NVIDIA")
int32 DedicatedVRAMMB = 0;

UPROPERTY(BlueprintReadOnly, Category = "Apex|NVIDIA")
bool bIs8GBVRAMClassOrLess = true;

UPROPERTY(BlueprintReadOnly, Category = "Apex|NVIDIA")
FString StatusSummary = TEXT("Not yet probed");
};

USTRUCT(BlueprintType)
struct FApexRuntimePerfMetrics
{
GENERATED_BODY()

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
float FPS = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
float FrameTimeMs = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
float EngineAllocatedVRAMMB = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
float DedicatedVRAMMB = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
float VRAMUsageRatio = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
int32 TexturePoolSizeMB = 0;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
float SystemRAMUsedMB = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
float SystemRAMTotalMB = 0.0f;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
bool bVRAMWarningActive = false;

UPROPERTY(BlueprintReadOnly, Category = "Apex|Perf")
FString RecommendedAction;
};