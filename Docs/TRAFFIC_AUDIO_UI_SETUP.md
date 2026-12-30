# Guide Trafic, Audio & Interface — Phase 6

## 1. Trafic IA & Feux de circulation
1. Créer 2 à 3 Blueprints enfants de `AApexTrafficVehicleActor` (citadine, berline, utilitaire) avec leurs meshes et `LightMaterialSlotIndex` si le matériau possède `BrakeEmissive` et `HeadlightEmissive`.
2. Placer un **`AApexTrafficManagerActor`** dans `L_ValDArdenne`, ajouter ces Blueprints dans `TrafficVehicleClasses`.
3. Placer des **`AApexTrafficLightActor`** aux carrefours : orienter la flèche `+X` (avant de l'acteur) **vers les voitures qui arrivent**. Décaler `InitialPhaseOffsetSec` (ex. `0` sur l'axe Nord-Sud, `17` sur l'axe Est-Ouest). Paramètre scalaire matériau : `LightState` (`0` = rouge, `1` = jaune, `2` = vert).

## 2. Audio Dynamique (MetaSounds / SoundWaves)
Ajouter le composant **`UApexVehicleAudioComponent`** sur `BP_ArdenneGT8` et assigner vos assets dans `Content/Apex/Audio/` :
- `EngineLoopSound` (paramètres : `RPM`, `MaxRPM`, `Throttle`, `Load`, `Gear`, `bIsInterior`)
- `ExhaustLoopSound` (paramètres : `RPM`, `Throttle`, `bInTunnel`)
- `GearShiftOneShotSound` (son bref de passage de rapport)
- `TireRollLoopSound` (paramètres : `SpeedKmh`, `RoadWetness`, `SlipIntensity`, `SurfaceIndex`)
- `WindLoopSound` (paramètres : `SpeedKmh`, `bIsInterior`)
- `RainLoopSound` (paramètres : `RainIntensity`, `bIsInterior`, `WiperActive`)

L'isolation phonique d'habitacle s'active automatiquement en caméra `Cockpit` et `Dashboard` (filtre passe-bas + atténuation extérieure).

## 3. Interface (UMG)
Créer 3 Widget Blueprints dans `Content/Apex/UI/` :
- **`WBP_DrivingHUD`** (parent : `UApexHUDWidget`) — noms optionnels auto-liés : `SpeedText`, `GearText`, `RPMBar`, `SectorNameText`, `SpeedLimitText`, `ABSIndicator`, `TCSIndicator`, `ESCIndicator`, `HeadlightIndicator`, `LeftSignalIndicator`, `RightSignalIndicator`. Assigner dans `BP_ApexGameMode` → `HUDClass` (`BP_ApexHUD`).
- **`WBP_MainMenu`** (parent : `UApexMainMenuWidget`) — connecter vos boutons à `SelectWeatherAndTime`, `StartDriving("L_ValDArdenne")`, `ResumeDriving`, `QuitGameApp`.
- **`WBP_GraphicsSettings`** (parent : `UApexSettingsWidget`) — connecter au bouton dédié `ApplyRTX5060TiRecommendedPreset`, presets, DLSS, Frame Gen, Reflex, HWRT, sliders de qualité, AO, Motion Blur et densité du trafic, puis `ApplyAndSaveSettings`.