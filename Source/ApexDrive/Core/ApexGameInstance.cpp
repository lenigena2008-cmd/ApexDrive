#include "Core/ApexGameInstance.h"

void UApexGameInstance::SetPendingWeatherAndTime(EApexWeatherPreset Weather, EApexTimePreset TimePreset)
{
PendingWeatherPreset = Weather;
PendingTimePreset = TimePreset;
bHasPendingSessionOverrides = true;
}

void UApexGameInstance::ClearPendingSessionOverrides()
{
bHasPendingSessionOverrides = false;
}

float UApexGameInstance::TimePresetToHours(EApexTimePreset Preset)
{
switch (Preset)
{
case EApexTimePreset::Dawn:     return 6.25f;
case EApexTimePreset::Morning:  return 9.50f;
case EApexTimePreset::Midday:   return 13.00f;
case EApexTimePreset::Sunset:   return 19.50f;
case EApexTimePreset::Twilight: return 21.25f;
case EApexTimePreset::Night:    return 23.50f;
default:                        return 10.50f;
}
}