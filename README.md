# ApexDrive

Simulateur de conduite en monde ouvert photoréaliste sous **Unreal Engine 5.5 (C++)**, conçu pour être packagé en **application native Windows 11 64-bit (`ApexDrive.exe`)**.

## Matériel de référence
- **GPU :** NVIDIA GeForce RTX 5060 Ti 8 Go VRAM
- **CPU :** AMD Ryzen 5 5600
- **RAM :** 16 Go DDR4
- **OS :** Windows 11 64-bit
- **Cible :** 1920 x 1080 @ 60 FPS (mesure réelle à effectuer localement)

## Prérequis locaux
1. Unreal Engine **5.5**
2. Visual Studio 2022 avec la charge de travail *Game development with C++*
3. Git et Git LFS

## Démarrage rapide
1. Vérifier l'intégrité du dépôt :
```powershell
.\Scripts\Verify_Repo_Integrity.ps1
```
2. Générer les fichiers Visual Studio : clic droit sur `ApexDrive.uproject` → **Generate Visual Studio project files**.
3. Ouvrir `ApexDrive.sln` et compiler en **Development Editor | Win64**.
4. Ouvrir `ApexDrive.uproject` et assembler les Blueprints, cartes, Niagara, MetaSounds et Widgets UMG (voir `Docs/`).

## Packaging & Profiling Windows (`.exe`)
```powershell
# Build autonome Shipping
.\Scripts\Package_Win64.ps1 -Configuration Shipping

# Build Development + trace Unreal Insights
.\Scripts\Package_Win64.ps1 -Configuration Development
.\Scripts\Profile_Win64.ps1 -Configuration Development -EnableUnrealInsights

# Vérification des plugins NVIDIA UE 5.5 installés localement
.\Scripts\Check_NVIDIA_Plugins.ps1
```

## Documentation
- [`Docs/ARCHITECTURE.md`](Docs/ARCHITECTURE.md) — modules C++ et flux de données
- [`Docs/BUILD_WINDOWS_EXE.md`](Docs/BUILD_WINDOWS_EXE.md) — compilation et export `ApexDrive.exe`
- [`Docs/WEATHER_AND_DAYNIGHT.md`](Docs/WEATHER_AND_DAYNIGHT.md) — paramètres Niagara et pare-brise
- [`Docs/TRAFFIC_AUDIO_UI_SETUP.md`](Docs/TRAFFIC_AUDIO_UI_SETUP.md) — trafic, feux, MetaSounds et UMG
- [`Docs/NVIDIA_OPTIMIZATION_AND_PROFILING.md`](Docs/NVIDIA_OPTIMIZATION_AND_PROFILING.md) — plugins NVIDIA, TSR et VRAM 8 Go
- [`Docs/THIRD_PARTY_AND_ASSETS.md`](Docs/THIRD_PARTY_AND_ASSETS.md) — inclus vs à ajouter localement
- [`Docs/QA_AND_RELEASE_CHECKLIST.md`](Docs/QA_AND_RELEASE_CHECKLIST.md) — checklist complète avant release

## Statut réel des 8 phases
- **Phase 1 — Fondation :** Code et configs poussés sur GitHub.
- **Phase 2 — Véhicule (*Ardenne GT8*) :** Code C++ poussé (physique Chaos, ABS/TCS/ESC, 5 caméras, adhérence, éclairage, télémétrie).
- **Phase 3 — Monde ouvert (*Val d'Ardenne*) :** Code C++ et config World Partition poussés.
- **Phase 4 — Qualité visuelle & App Windows :** Code C++ (`ApexVehicleMaterialComponent`, `ApexVisualDirectorActor`), packaging Win64 et guide `BUILD_WINDOWS_EXE.md`.
- **Phase 5 — Météo dynamique & Cycle jour/nuit :** Code C++ (`ApexWeatherDirectorActor`, `ApexVehicleWeatherEffectsComponent`) et guide `WEATHER_AND_DAYNIGHT.md`.
- **Phase 6 — Immersion (Trafic, Audio, UI) :** Code C++ (`ApexGameInstance`, trafic IA poolé, feux, `ApexVehicleAudioComponent`, HUD/menu/paramètres) et guide `TRAFFIC_AUDIO_UI_SETUP.md`.
- **Phase 7 — Optimisation NVIDIA & VRAM 8 Go :** Code C++ (`ApexNVIDIASubsystem`, fallback TSR, garde-fous VRAM 8 Go), scripts de vérification/profiling et guide `NVIDIA_OPTIMIZATION_AND_PROFILING.md`.
- **Phase 8 — Finalisation :** `LICENSE` (MIT), docs architecture/dépendances/QA, script `Verify_Repo_Integrity.ps1` et `README.md` finalisé.

**Reste à exécuter localement :** compilation Visual Studio / UE 5.5, création des assets/cartes/Blueprints/Niagara/MetaSounds/UMG, installation éventuelle des plugins NVIDIA officiels, profiling réel sur RTX 5060 Ti et génération du `.exe` `Shipping`.

## Licence
Code source sous licence [MIT](LICENSE).