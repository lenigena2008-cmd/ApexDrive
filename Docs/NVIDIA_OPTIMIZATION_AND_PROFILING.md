# Optimisation NVIDIA & Profiling — Phase 7

## 1. Statut réel des intégrations NVIDIA
- **Détection & fallback TSR (`UApexNVIDIASubsystem` + `UApexGameUserSettings`) :** implémenté en C++.
- **Plugins binaires officiels NVIDIA (DLSS Super Resolution, Streamline / DLSS Frame Generation, Reflex) :** **NON inclus dans le dépôt** (licences propriétaires) et **NON encore testés localement**.

Ne jamais activer ou annoncer DLSS Frame Generation / Reflex comme opérationnels tant que le test ci-dessous n'est pas validé sur votre RTX 5060 Ti.

## 2. Installer et vérifier les plugins officiels UE 5.5
1. Télécharger depuis le portail officiel NVIDIA Developer (ou Fab) les plugins **DLSS Super Resolution** et **Streamline (DLSS Frame Generation & Reflex)** correspondant **exactement** à votre version mineure d'Unreal Engine (`5.5.x`).
2. Extraire dans `ApexDrive/Plugins/NVIDIA/`.
3. Lancer la vérification de compatibilité dans PowerShell :
```powershell
.\Scripts\Check_NVIDIA_Plugins.ps1
```
4. Ouvrir `ApexDrive.uproject` → **Edit → Plugins**, activer les plugins NVIDIA correspondants, redémarrer et vérifier dans les logs qu'il n'y a aucune erreur de chargement DX12/SM6.
5. Vérifier dans la console UE (`²` ou `~`) les noms et valeurs exactes des CVars du plugin installé :
   - `r.NGX.DLSS.Enable ?`
   - `r.NGX.DLSS.Quality ?`
   - `r.Streamline.DLSSG.Enable ?`
   - `r.Streamline.Reflex.Mode ?`

## 3. Protocole de profiling réel (RTX 5060 Ti 8 Go / Ryzen 5 5600 / 16 Go RAM)
Cible : **1920 × 1080 @ 60 FPS** (`<= 16,6 ms` / frame), VRAM totale **≤ 7,2 Go** (marge pour Windows 11 DWM).

Lancer un build `Development` avec trace Unreal Insights :
```powershell
.\Scripts\Profile_Win64.ps1 -Configuration Development -EnableUnrealInsights
```

Dans la console en jeu, relever les **vraies valeurs** sur 4 scénarios (clair midi, pluie forte jour, nuit ville, tunnel montagne) :
- `stat unit` (Frame / Game / Draw / GPU ms)
- `stat gpu` (coût Lumen, VSM, BasePass, PostProcess)
- `stat streaming` (utilisation réelle du pool de textures vs `3200 MB`)
- `stat memory` et `memreport -full`

## 4. Garde-fous VRAM 8 Go intégrés
- `UApexGameUserSettings` maintient **Hardware Ray Tracing = Off** et **Frame Generation = Off** sur le preset par défaut **Ultra Realistic**.
- `UApexNVIDIASubsystem::EnforceVRAMGuardrails()` vérifie le ratio mémoire moteur sur GPU ≤ 8 Go et peut abaisser `r.Streaming.PoolSize` (plancher `2000 MB`) et couper HWRT / Frame Generation au-delà de `88 %`.
- Tant que le plugin DLSS n'est pas installé, `EApexDLSSMode` applique automatiquement **TSR** (`r.ScreenPercentage` = `67 %` Quality, `58 %` Balanced, `50 %` Performance) pour éviter un coût GPU inutile en 1080p natif.