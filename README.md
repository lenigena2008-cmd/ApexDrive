# ApexDrive

Simulateur de conduite en monde ouvert photoréaliste sous **Unreal Engine 5.5 (C++)**, packagé en **application native Windows 11 64-bit (`.exe`)**.

## Matériel de référence
- **GPU :** NVIDIA GeForce RTX 5060 Ti 8 Go VRAM
- **CPU :** AMD Ryzen 5 5600
- **RAM :** 16 Go DDR4
- **OS :** Windows 11 64-bit
- **Cible :** 1920 x 1080 @ 60 FPS

## Prérequis
1. Unreal Engine **5.5**
2. Visual Studio 2022 avec la charge de travail *Game development with C++*
3. Git et Git LFS

## Compiler pour l'éditeur
1. Clic droit sur `ApexDrive.uproject` → **Generate Visual Studio project files**.
2. Ouvrir `ApexDrive.sln` et compiler en **Development Editor | Win64**.
3. Ouvrir `ApexDrive.uproject`.

## Générer l'application Windows autonome (`.exe`)
Voir [`Docs/BUILD_WINDOWS_EXE.md`](Docs/BUILD_WINDOWS_EXE.md) :
```powershell
.\Scripts\Package_Win64.ps1 -Configuration Shipping
```

## Statut des phases
- **Phase 1 — Fondation :** Code et configs poussés sur GitHub.
- **Phase 2 — Véhicule (Ardenne GT8) :** Code C++ poussé (physique Chaos, ABS/TCS/ESC, 5 caméras, adhérence sol/pluie, phares/clignotants/essuie-glaces, télémétrie).
- **Phase 3 — Monde ouvert (Val d'Ardenne) :** Code C++ et configs World Partition poussés (routes splines, HISM végétation, volumes de secteurs/tunnels, `UApexWorldManagerSubsystem`).
- **Phase 4 — Qualité visuelle & App Windows :** Code C++ poussé (`ApexVehicleMaterialComponent`, `ApexVisualDirectorActor`, config packaging Win64, script `Scripts/Package_Win64.ps1`).
- **Phase 5 — Météo dynamique & Cycle jour/nuit :** Code C++ poussé (`ApexWeatherDirectorActor`, `ApexVehicleWeatherEffectsComponent`, guide `Docs/WEATHER_AND_DAYNIGHT.md`).
- **Phase 6 — Immersion (Trafic, Audio, UI) :** Code C++ poussé (`ApexGameInstance`, trafic IA poolé, feux, `ApexVehicleAudioComponent`, HUD/menu/paramètres, guide `Docs/TRAFFIC_AUDIO_UI_SETUP.md`).
- **Phase 7 — Optimisation NVIDIA & VRAM 8 Go :** Code C++ poussé (`ApexNVIDIASubsystem`, garde-fous VRAM 8 Go, fallback TSR automatique, scripts `Check_NVIDIA_Plugins.ps1` et `Profile_Win64.ps1`, guide `Docs/NVIDIA_OPTIMIZATION_AND_PROFILING.md`). Binaires officiels NVIDIA DLSS/Streamline/Reflex à installer et tester localement sur RTX 5060 Ti.
- **Phase 8 — Finalisation :** À venir.