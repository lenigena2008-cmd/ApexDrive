# Guide Matériaux PBR & Éclairage — Phase 4

## 1. Créer le Material Parameter Collection (`MPC_ApexEnvironment`)
Emplacement : `Content/Apex/Weather/MPC_ApexEnvironment`

Ajouter ces **6 Scalar Parameters** (noms exacts lus par `AApexVisualDirectorActor`) :
- `RoadWetness` (défaut `0.0`)
- `PuddleCoverage` (défaut `0.0`)
- `AsphaltDarkening` (défaut `0.0`)
- `RainRippleStrength` (défaut `0.0`)
- `NightFactor` (défaut `0.0`)
- `StreetlightEmissive` (défaut `0.0`)

Assigner `MPC_ApexEnvironment` sur l'instance de `AApexVisualDirectorActor` dans la scène.

## 2. Matériau Maître Carrosserie (`M_CarPaint_ClearCoat`)
- **Shading Model** : `Clear Coat`
- **Paramètres** (noms exacts lus par `UApexVehicleMaterialComponent`) :
  - Vector : `BaseColor`
  - Scalar : `Metallic` (`0.88`), `Roughness` (`0.22`), `ClearCoat` (`1.0`), `ClearCoatRoughness` (`0.04`), `FlakeIntensity` (`0.35`), `Wetness` (`0.0`)
- **Micro-paillettes** : texture normal/noise tileée à haute fréquence (ex. UV × 40) multipliée par `FlakeIntensity` puis injectée dans la normale de base (sous le vernis).
- **Effet pluie** : interpoler `ClearCoatRoughness` vers `0.01` et assombrir légèrement `BaseColor` quand `Wetness` monte vers `1.0`.

## 3. Matériau Maître Asphalte Mouillé & Flaques (`M_Road_WetAsphalt`)
- Importer `MPC_ApexEnvironment` via le nœud `CollectionParameter`.
- **Assombrissement** : `BaseColor * Lerp(1.0, 0.35, AsphaltDarkening)`.
- **Rugosité mouillée** : `Lerp(AsphaltRoughness, 0.12, RoadWetness)`.
- **Flaques** : utiliser un bruit monde (`WorldPosition.XY`) combiné au masque `PuddleCoverage` ; dans les zones de flaque, forcer :
  - `Roughness = 0.02` (reflets nets Lumen / lumières / bâtiments)
  - `Normal = Flat (0, 0, 1)` perturbé par les ondes de pluie (`RainRippleStrength`).

## 4. Verre, Pare-brise & Phares
- **Feux (`M_CarEmissive`)** : paramètre scalaire `EmissiveIntensity` multiplié par la couleur (blanc froid phares, rouge stop, ambre clignotants).
- **Disques de frein (`M_BrakeDisc`)** : paramètre scalaire `DiscHeat` pilotant un dégradé émissif orange-rouge (`0` = froid, `1` = incandescence).
- **Pare-brise (`M_CarGlass`)** : `Blend Mode = Translucent`, `Lighting Mode = Surface Forward Shading`, paramètres `WindowTint`, `Wetness`, `WiperAngleDeg` (gouttes animées branchées en Phase 5).

## 5. Éclairage de référence & Budget 8 Go VRAM
- Placer un `AApexVisualDirectorActor` par carte.
- Garder **Lumen Software RT** par défaut (**Ultra Realistic**) pour tenir 60 FPS en 1080p sans déborder les 8 Go de VRAM.
- Les lampadaires poolés ont `CastShadows = false` volontairement : un seul rayon de soleil (Directional Light) + les phares de la voiture projettent des ombres VSM.