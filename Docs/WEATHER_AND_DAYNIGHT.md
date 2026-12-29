# Guide Météo Dynamique & Cycle Jour/Nuit — Phase 5

## 1. Mise en place dans la carte (`L_ValDArdenne` / `L_TestProvingGround`)
1. Placer un **`AApexWeatherDirectorActor`** dans le niveau.
2. Vérifier la présence d'un **`AApexVisualDirectorActor`**, d'une **`DirectionalLight`** (soleil), d'une **`SkyLight`** et d'un **`ExponentialHeightFog`** (ils sont auto-détectés au `BeginPlay` si laissés vides).
3. Régler **`MaxDaySunIntensity`** selon l'unité choisie sur la `DirectionalLight` (env. `10.0` en Unitless ou `75000.0` en Lux).
4. Garder **`bPeriodicSkyRecapture = false`** si *Real Time Capture* est activé sur la `SkyLight`.

## 2. Systèmes Niagara à créer dans `Content/Apex/Weather/`
1. **`NS_Rain`** (assigner à `RainNiagaraSystem` sur `AApexWeatherDirectorActor`) :
   - Paramètres User exacts : `RainIntensity` (Float 0..1), `WindVector` (Vector).
   - Zone de spawn recommandée : boîte `2400 × 2400 × 400 cm` (centrée automatiquement au-dessus de la caméra ; désactivée en tunnel).
2. **`NS_WheelSpray`** (assigner à `WheelSpraySystem` sur `UApexVehicleWeatherEffectsComponent` dans `BP_ArdenneGT8`) :
   - Paramètres User exacts : `SprayIntensity` (Float 0..1.5), `CarSpeedMs` (Float).
3. **`NS_PuddleSplash`** (assigner à `PuddleSplashSystem` sur `UApexVehicleWeatherEffectsComponent`) :
   - Paramètre User exact : `SplashScale` (Float 0.5..1.8).

## 3. Matériau Pare-Brise (`M_CarGlass`)
Paramètres scalaires exacts pilotés par `UApexVehicleMaterialComponent` + `UApexVehicleWeatherEffectsComponent` :
- `WindowTint` (opacité/teinte)
- `Wetness` (film d'eau global 0..1)
- `DropletDensity` (gouttes accumulées, effacées dans la zone de balayage)
- `RainFlowSpeed` (vitesse d'écoulement liée à la vitesse du véhicule)
- `WiperAngleDeg` (angle courant 0..105° pour masquer proprement les gouttes derrière les balais)

## 4. Budget Performance (RTX 5060 Ti 8 Go @ 1080p)
- Les particules de pluie suivent la caméra en boîte locale (coût GPU constant et très faible).
- Les flaques et reflets passent par `MPC_ApexEnvironment` + rugosité dynamique (pas de double passe de rendu Planar Reflection gourmande en VRAM).
- Sur le preset *Performance*, désactiver `bEnableVolumetricFog` si besoin pour libérer ~1 ms GPU.