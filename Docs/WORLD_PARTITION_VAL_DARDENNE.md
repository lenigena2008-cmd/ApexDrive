# Guide World Partition — Région « Val d'Ardenne » (2 km × 2 km)

## 1. Créer la carte World Partition dans UE 5.5
1. **File → New Level → Open World** (World Partition activé par défaut).
2. Enregistrer sous : `Content/Maps/L_ValDArdenne.umap`.
3. Dans **World Settings → World Partition Setup** :
   - Garder **Enable Streaming** activé.
   - **Cell Size** : `12800` (128 m) — adapté à une conduite rapide sans surcharger la RAM (16 Go).
   - **Loading Range** : `45000` (450 m) pour le grille principale, `25000` (250 m) pour la végétation dense.

## 2. Configurer le HLOD (Hierarchical Level of Detail)
1. Créer un asset **HLOD Layer** : `Content/Apex/Environment/HLOD_ValDArdenne_Instanced` (Type : *Instancing*).
2. L'assigner comme **Default HLOD Layer** dans *World Settings*.
3. Lancer **Build → Build HLODs** après placement des bâtiments, rochers et routes.

## 3. Matériaux Physiques requis (détection Phase 2 & 3)
Créer dans `Content/Apex/Environment/PhysMats/` (les noms doivent contenir les mots-clés exacts lus par `AApexSportsCarPawn::ClassifySurface` et `AApexFoliageClusterActor`) :
- `PM_DryAsphalt`
- `PM_WetAsphalt`
- `PM_Puddle`
- `PM_Cobblestone`
- `PM_Gravel`
- `PM_Grass`

## 4. Implanter les 4 secteurs avec les acteurs C++
1. **Routes** : placer des `AApexRoadSplineActor`, assigner un segment de route + `RoadPhysicalMaterial` + glissières/lampadaires si besoin (`MountainRoad` / `UrbanStreet` / `Highway`).
2. **Végétation / Rochers** : placer des `AApexFoliageClusterActor`, régler `TargetInstanceCount`, `MaxSlopeAngleDeg`, puis cliquer **RegenerateInstances**.
3. **Zones & Tunnels** : placer des `AApexRegionSectorVolume` autour de chaque secteur et un volume avec `bIsTunnelZone = true` dans le tunnel de montagne / autoroute.

## 5. Profiling recommandé (RTX 5060 Ti 8 Go / Ryzen 5 5600)
Dans la console UE (`²` / `~`) en Play-In-Editor Standalone :
- `stat unit` (Game / Draw / GPU / Frame ms — cible <= 16.6 ms pour 60 FPS)
- `stat gpu` (vérifier Lumen, VSM et BasePass)
- `stat streaming` (surveiller le pool de textures <= 3200 MB sur 8 Go VRAM)
- `r.Streaming.PoolSize` (vérifier la limite active)