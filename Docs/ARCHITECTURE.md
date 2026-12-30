# Architecture C++ — ApexDrive (UE 5.5)

## 1. Modules dans `Source/ApexDrive/`

- **`Core/`**
  - `ApexGameInstance` : conserve les choix de session (météo, heure, finition/couleur carrosserie) entre le menu principal et la carte.
  - `ApexGameMode` : configure `ApexSportsCarPawn`, `ApexPlayerController` et `ApexHUD`.
  - `ApexPlayerController` : gestion du contrôleur joueur et des entrées.
  - `ApexGameUserSettings` : persistance des réglages graphiques, presets (`Performance`, `Ultra Realistic`, `Extreme Quality`), CVars rendu, budget VRAM/VSM, fallback TSR automatique et densité de trafic.
- **`Vehicle/`**
  - `ApexVehicleTypes` : enums et structure `FApexVehicleTelemetry`.
  - `ApexSportsCarPawn` : véhicule *Ardenne GT8* (physique Chaos, aides ABS/TCS/ESC, caméras, adhérence selon surface et humidité, phares/clignotants/essuie-glaces, broadcast `OnTelemetryUpdated`).
- **`World/`**
  - `ApexWorldTypes` : descripteurs de secteurs (`FApexSectorDescriptor`) et types d'environnement.
  - `ApexRoadSplineActor` : définition des routes par spline et limite de vitesse associée.
  - `ApexWorldManagerSubsystem` : registre des routes, suivi du secteur actif (`OnSectorChanged`) et détection tunnel (`IsPlayerInTunnel()`, `OnTunnelStateChanged`).
- **`Visual/`**
  - `ApexVisualTypes` : `FApexCarPaintConfig` et `FApexEnvironmentVisualParams`.
  - `ApexVisualDirectorActor` : centralise les paramètres globaux de scène (`MPC_ApexEnvironment`, éclairage urbain nocturne).
  - `ApexVehicleMaterialComponent` : instances dynamiques (MID) carrosserie, phares, feux stop, clignotants, échauffement disques et pare-brise (`SetWindshieldRainParams`).
- **`Weather/`**
  - `ApexWeatherTypes` : presets météo/heure et `FApexWeatherState`.
  - `ApexWeatherDirectorActor` : cycle jour/nuit calibré (~50°N), transitions pluie/brouillard/vent, mouillage rapide / séchage lent de la chaussée, coupure pluie en tunnel.
  - `ApexVehicleWeatherEffectsComponent` : projections d'eau (4 émetteurs Niagara par roue), éclaboussures flaques et accumulation/essuyage des gouttes sur le pare-brise.
- **`Traffic/`**
  - `ApexTrafficTypes` : `EApexTrafficLightState` et `EApexTrafficDensity`.
  - `ApexTrafficLightActor` : cycle tricolore déphasable via paramètre matériau `LightState`.
  - `ApexTrafficVehicleActor` : IA cinématique légère sur spline (sans simulation Chaos lourde), détection d'obstacles et de feux rouges.
  - `ApexTrafficManagerActor` : pool réutilisable (`Off` / `Low` / `Medium` / `High`, 0 à 20 véhicules) et recyclage autour du joueur.
- **`Audio/`**
  - `ApexVehicleAudioComponent` : 5 boucles audio (`Engine`, `Exhaust`, `Tire`, `Wind`, `Rain`) + passage de rapport one-shot, filtres passe-bas et isolation d'habitacle en vues `Cockpit` / `Dashboard`.
- **`UI/`**
  - `ApexHUD` & `ApexHUDWidget` : affichage événementiel (zéro `Tick`) via `BindWidgetOptional`.
  - `ApexMainMenuWidget` : sélection météo/heure, lancement carte, reprise et sortie.
  - `ApexSettingsWidget` : liaison UMG vers `UApexGameUserSettings` et `AApexTrafficManagerActor` (dont preset RTX 5060 Ti 8 Go).
- **`Graphics/`**
  - `ApexGraphicsTypes` : enums graphiques, `FApexNVIDIACapabilities` et `FApexRuntimePerfMetrics`.
  - `ApexNVIDIASubsystem` : détection runtime des plugins/CVars NVIDIA, échantillonnage FPS/VRAM/RAM et garde-fou VRAM 8 Go (`EnforceVRAMGuardrails`).

## 2. Flux de données principal
1. **Entrées / Physique :** `ApexSportsCarPawn` publie `FApexVehicleTelemetry` via `OnTelemetryUpdated`.
2. **Consommateurs véhicule :** `ApexVehicleMaterialComponent`, `ApexVehicleWeatherEffectsComponent`, `ApexVehicleAudioComponent` et `ApexHUDWidget` réagissent à la télémétrie.
3. **Météo & Monde :** `ApexWeatherDirectorActor` lit `ApexWorldManagerSubsystem::IsPlayerInTunnel()` et pousse ses états vers `ApexVisualDirectorActor`, `ApexSportsCarPawn::SetRoadWetness()` et `OnWeatherUpdated` (audio/trafic).
4. **Graphismes & VRAM :** `ApexSettingsWidget` met à jour `ApexGameUserSettings` (et `ApexTrafficManagerActor`), tandis que `ApexNVIDIASubsystem` inspecte les CVars actives (DLSS/Streamline/Reflex ou fallback TSR) et la consommation VRAM.

## 3. Outillage (`Scripts/`)
- `Verify_Repo_Integrity.ps1` : audit statique du dépôt et des fichiers clés.
- `Check_NVIDIA_Plugins.ps1` : contrôle de présence et compatibilité UE `5.5` des `.uplugin` dans `Plugins/`.
- `Package_Win64.ps1` : packaging autonome Windows 64-bit (`Development` ou `Shipping`).
- `Profile_Win64.ps1` : lancement du `.exe` packagé avec option Unreal Insights (`-EnableUnrealInsights`).