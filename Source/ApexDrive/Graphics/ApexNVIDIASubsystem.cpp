#include "Graphics/ApexNVIDIASubsystem.h"
#include "Core/ApexGameUserSettings.h"
#include "DynamicRHI.h"
#include "RHI.h"
#include "HAL/IConsoleManager.h"
#include "HAL/PlatformMemory.h"
#include "Interfaces/IPluginManager.h"
#include "Misc/App.h"

void UApexNVIDIASubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
Super::Initialize(Collection);
RefreshCapabilities();
}

bool UApexNVIDIASubsystem::IsAnyPluginEnabled(const TArray<FString>& CandidateNames)
{
IPluginManager& PluginMgr = IPluginManager::Get();
for (const FString& Name : CandidateNames)
{
const TSharedPtr<IPlugin> Plugin = PluginMgr.FindPlugin(Name);
if (Plugin.IsValid() && Plugin->IsEnabled())
{
return true;
}
}
return false;
}

void UApexNVIDIASubsystem::RefreshCapabilities()
{
Capabilities = FApexNVIDIACapabilities();

Capabilities.bDLSSPluginEnabled = IsAnyPluginEnabled({ TEXT("DLSS"), TEXT("NGX") });
Capabilities.bStreamlinePluginEnabled = IsAnyPluginEnabled({
TEXT("Streamline"),
TEXT("StreamlineCore"),
TEXT("StreamlineDLSSG"),
TEXT("StreamlineReflex")
});

IConsoleManager& CM = IConsoleManager::Get();
Capabilities.bDLSSCVarAvailable = (CM.FindConsoleVariable(TEXT("r.NGX.DLSS.Enable")) != nullptr);
Capabilities.bFrameGenCVarAvailable = (CM.FindConsoleVariable(TEXT("r.Streamline.DLSSG.Enable")) != nullptr);
Capabilities.bReflexCVarAvailable = (CM.FindConsoleVariable(TEXT("r.Streamline.Reflex.Mode")) != nullptr);

if (GDynamicRHI)
{
Capabilities.GPUAdapterName = GRHIAdapterName;

FTextureMemoryStats MemStats;
GDynamicRHI->RHIGetTextureMemoryStats(MemStats);
if (MemStats.IsValid() && MemStats.DedicatedVideoMemory > 0)
{
Capabilities.DedicatedVRAMMB = static_cast<int32>(MemStats.DedicatedVideoMemory / (1024LL * 1024LL));
Capabilities.bIs8GBVRAMClassOrLess = (Capabilities.DedicatedVRAMMB <= 8600);
}
}

TArray<FString> ActiveFeatures;
if (Capabilities.bDLSSCVarAvailable) ActiveFeatures.Add(TEXT("DLSS"));
if (Capabilities.bFrameGenCVarAvailable) ActiveFeatures.Add(TEXT("FrameGen"));
if (Capabilities.bReflexCVarAvailable) ActiveFeatures.Add(TEXT("Reflex"));

if (ActiveFeatures.Num() > 0)
{
Capabilities.StatusSummary = FString::Printf(
TEXT("CVars NVIDIA detectees : %s (test visuel et profiling requis)"),
*FString::Join(ActiveFeatures, TEXT(", ")));
}
else
{
Capabilities.StatusSummary = TEXT("Plugins NVIDIA officiels absents - fallback TSR actif");
}

UE_LOG(LogTemp, Log, TEXT("[ApexNVIDIA] GPU=%s | VRAM=%d MB | %s"),
*Capabilities.GPUAdapterName,
Capabilities.DedicatedVRAMMB,
*Capabilities.StatusSummary);
}

FApexRuntimePerfMetrics UApexNVIDIASubsystem::SampleRuntimeMetrics()
{
if (Capabilities.DedicatedVRAMMB <= 0 && GDynamicRHI)
{
RefreshCapabilities();
}

FApexRuntimePerfMetrics Out;

const double RawDeltaSec = FApp::GetDeltaTime();
if (RawDeltaSec > 0.0001 && RawDeltaSec < 2.0)
{
const float CurrentMs = static_cast<float>(RawDeltaSec * 1000.0);
SmoothedFrameTimeMs = FMath::Lerp(SmoothedFrameTimeMs, CurrentMs, 0.12f);
}
Out.FrameTimeMs = SmoothedFrameTimeMs;
Out.FPS = (SmoothedFrameTimeMs > 0.01f) ? (1000.0f / SmoothedFrameTimeMs) : 0.0f;

if (GDynamicRHI)
{
FTextureMemoryStats TexStats;
GDynamicRHI->RHIGetTextureMemoryStats(TexStats);
if (TexStats.IsValid())
{
const int64 AllocBytes = FMath::Max<int64>(TexStats.AllocatedMemorySize, 0);
const int64 DedBytes = FMath::Max<int64>(TexStats.DedicatedVideoMemory, 0);

Out.EngineAllocatedVRAMMB = static_cast<float>(static_cast<double>(AllocBytes) / (1024.0 * 1024.0));
Out.DedicatedVRAMMB = static_cast<float>(static_cast<double>(DedBytes) / (1024.0 * 1024.0));
if (Out.DedicatedVRAMMB > 1.0f)
{
Out.VRAMUsageRatio = Out.EngineAllocatedVRAMMB / Out.DedicatedVRAMMB;
}
}
}

if (IConsoleVariable* PoolCVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.Streaming.PoolSize")))
{
Out.TexturePoolSizeMB = PoolCVar->GetInt();
}

const FPlatformMemoryStats SysStats = FPlatformMemory::GetStats();
Out.SystemRAMUsedMB = static_cast<float>(static_cast<double>(SysStats.UsedPhysical) / (1024.0 * 1024.0));
Out.SystemRAMTotalMB = static_cast<float>(static_cast<double>(SysStats.TotalPhysical) / (1024.0 * 1024.0));

if (Out.VRAMUsageRatio >= VRAMWarningThresholdRatio && Out.DedicatedVRAMMB > 0.0f)
{
Out.bVRAMWarningActive = true;
Out.RecommendedAction = TEXT("VRAM proche du plafond : desactiver HWRT / Frame Generation ou reduire le Texture Pool a 2500 MB.");
}
else
{
Out.RecommendedAction = TEXT("OK - verifier aussi stat gpu / stat streaming pour le cout total.");
}

return Out;
}

bool UApexNVIDIASubsystem::EnforceVRAMGuardrails(bool bApplyCorrections)
{
const FApexRuntimePerfMetrics Metrics = SampleRuntimeMetrics();
if (!Metrics.bVRAMWarningActive || !Capabilities.bIs8GBVRAMClassOrLess)
{
bGuardrailAlreadyTriggered = false;
return false;
}

OnVRAMWarning.Broadcast(Metrics);

if (!bAutoVRAMProtection || !bApplyCorrections || bGuardrailAlreadyTriggered)
{
return true;
}

bGuardrailAlreadyTriggered = true;

if (UApexGameUserSettings* Settings = UApexGameUserSettings::GetApexGameUserSettings())
{
if (Settings->IsHardwareRayTracingEnabled())
{
Settings->SetHardwareRayTracingEnabled(false);
}
if (Settings->IsFrameGenerationEnabled())
{
Settings->SetFrameGenerationEnabled(false);
}
Settings->ApplyNonResolutionSettings();
}

if (IConsoleVariable* PoolCVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.Streaming.PoolSize")))
{
const int32 CurrentPool = PoolCVar->GetInt();
const int32 ReducedPool = FMath::Max(2000, CurrentPool - 500);
PoolCVar->Set(ReducedPool, ECVF_SetByGameSetting);
UE_LOG(LogTemp, Warning, TEXT("[ApexNVIDIA] Garde-fou VRAM 8 Go declenche (%.0f/%.0f MB). Pool reduit de %d a %d MB."),
Metrics.EngineAllocatedVRAMMB, Metrics.DedicatedVRAMMB, CurrentPool, ReducedPool);
}

return true;
}