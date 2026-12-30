# Dépendances, Plugins & Assets — ApexDrive

## 1. Inclus dans ce dépôt GitHub
- Code source C++ (`Source/ApexDrive/`), configuration moteur (`Config/DefaultEngine.ini`), fichier projet (`ApexDrive.uproject`).
- Scripts PowerShell (`Scripts/`) et documentation technique (`Docs/`).
- Dépendances moteur Unreal Engine 5.5 standard (`ApexDrive.Build.cs`) : `Core`, `CoreUObject`, `Engine`, `InputCore`, `EnhancedInput`, `ChaosVehicles`, `PhysicsCore`, `Niagara`, `UMG`, `AudioExtensions`, `Slate`, `SlateCore`, `RenderCore`, `RHI`, `Projects`.

## 2. Non inclus — À installer / créer localement
| Élément | Statut dans le dépôt | Action locale requise |
|---|---|---|
| Unreal Engine `5.5` & Visual Studio 2022 (C++) | Non inclus | Installer localement (DX12 / SM6) |
| Plugins NVIDIA officiels (DLSS, Streamline / Frame Gen, Reflex) | Non inclus (licences propriétaires) | Installer dans `Plugins/NVIDIA/`, activer dans UE 5.5, valider avec `Scripts/Check_NVIDIA_Plugins.ps1` |
| Cartes (`L_TestProvingGround`, `L_ValDArdenne`) | À assembler localement | Créer en World Partition et placer les acteurs directeurs |
| Véhicule `BP_ArdenneGT8` (Skeletal Mesh + Physics Asset + matériaux) | À assembler localement | Configurer les slots matériaux et composants Apex |
| Véhicules IA (`AApexTrafficVehicleActor`) & feux (`AApexTrafficLightActor`) | À assembler localement | Créer 2 à 3 Blueprints de trafic et matériaux `LightState` |
| Effets Niagara (`NS_Rain`, `NS_WheelSpray`, `NS_PuddleSplash`) | À créer localement | Respecter les paramètres User de `Docs/WEATHER_AND_DAYNIGHT.md` |
| Audio / MetaSounds (`Engine`, `Exhaust`, `GearShift`, `Tire`, `Wind`, `Rain`) | À créer localement | Respecter les noms de paramètres de `Docs/TRAFFIC_AUDIO_UI_SETUP.md` |
| Widgets UMG (`WBP_DrivingHUD`, `WBP_MainMenu`, `WBP_GraphicsSettings`) | À créer localement | Reparenter sur les classes C++ correspondantes |
| Assets d'environnement (routes, végétation, bâtiments) | Non inclus | Importer (Fab / Quixel / créations propres) en respectant leurs licences respectives |

## 3. Remarque sur les licences et Git LFS
- Avant d'ajouter des assets binaires (`.uasset`, `.umap`, textures, audio) dans le dépôt, vérifier qu'ils autorisent la redistribution et que **Git LFS** est configuré.
- Ne jamais publier de binaires ou clés propriétaires tiers sur un dépôt public.