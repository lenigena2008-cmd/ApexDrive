# ApexDrive

Simulateur de conduite en monde ouvert photoréaliste sous **Unreal Engine 5.5 (C++)**.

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

## Compiler le projet
1. Clic droit sur `ApexDrive.uproject` → **Generate Visual Studio project files**.
2. Ouvrir `ApexDrive.sln` et compiler en **Development Editor | Win64**.
3. Ouvrir `ApexDrive.uproject`.

## Statut des phases
- **Phase 1 — Fondation :** Code et configs poussés sur GitHub.
- **Phase 2 — Véhicule (Ardenne GT8) :** Code C++ poussé (physique Chaos, ABS/TCS/ESC, 5 caméras, adhérence sol/pluie, phares/clignotants/essuie-glaces, télémétrie). Intégration Blueprint/mesh à faire dans l'éditeur.
- **Phase 3 — Monde ouvert (Val d'Ardenne) :** Code C++ et configs World Partition poussés (générateur spline routes/glissières/lampadaires, scatter HISM végétation, volumes de secteurs/tunnels, `UApexWorldManagerSubsystem`, guide `Docs/WORLD_PARTITION_VAL_DARDENNE.md`). Carte `L_ValDArdenne.umap` et assets 3D à assembler dans l'éditeur.
- **Phases 4 à 8 :** À venir.