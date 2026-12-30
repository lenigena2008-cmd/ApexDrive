#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Graphics/ApexGraphicsTypes.h"
#include "ApexNVIDIASubsystem.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnApexVRAMWarning, const FApexRuntimePerfMetrics&, Metrics);

UCLASS()
class APEXDRIVE_API UApexNVIDIASubsystem : public UGameInstanceSubsystem
{
GENERATED_BODY()

public:
virtual void Initialize(FSubsystemCollectionBase& Collection) override;

UFUNCTION(BlueprintCallable, Category = "Apex|NVIDIA")
void RefreshCapabilities();

UFUNCTION(BlueprintPure, Category = "Apex|NVIDIA")
const FApexNVIDIACapabilities& GetCapabilities() const { return Capabilities; }

UFUNCTION(BlueprintPure, Category = "Apex|NVIDIA")
bool IsDLSSReady() const { return Capabilities.bDLSSCVarAvailable; }

UFUNCTION(BlueprintPure, Category = "Apex|NVIDIA")
bool IsFrameGenerationReady() const { return Capabilities.bFrameGenCVarAvailable; }

UFUNCTION(BlueprintPure, Category = "Apex|NVIDIA")
bool IsReflexReady() const { return Capabilities.bReflexCVarAvailable; }

UFUNCTION(BlueprintCallable, Category = "Apex|Perf")
FApexRuntimePerfMetrics SampleRuntimeMetrics();

UFUNCTION(BlueprintCallable, Category = "Apex|Perf")
bool EnforceVRAMGuardrails(bool bApplyCorrections = true);

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Perf")
bool bAutoVRAMProtection = true;

UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Apex|Perf", meta = (ClampMin = "0.70", ClampMax = "0.96"))
float VRAMWarningThresholdRatio = 0.88f;

UPROPERTY(BlueprintAssignable, Category = "Apex|Perf")
FOnApexVRAMWarning OnVRAMWarning;

private:
static bool IsAnyPluginEnabled(const TArray<FString>& CandidateNames);

FApexNVIDIACapabilities Capabilities;
float SmoothedFrameTimeMs = 16.67f;
bool bGuardrailAlreadyTriggered = false;
};