# Checklist QA & Préparation Release — ApexDrive

## 1. Audit du dépôt (avant compilation)
- [ ] Lancer ````powershell` : `.\Scripts\Verify_Repo_Integrity.ps1` (aucun fichier requis manquant, aucun dossier temporaire UE suivi par Git).
- [ ] Vérifier l'état Git : `git status` propre et synchronisé avec `origin/main`.

## 2. Compilation locale UE 5.5
- [ ] Clic droit sur `ApexDrive.uproject` → **Generate Visual Studio project files**.
- [ ] Compiler `ApexDrive.sln` en **Development Editor | Win64** sans erreur C++ ni linker.
- [ ] Ouvrir `ApexDrive.uproject` et vérifier l'Output Log (aucune erreur critique au démarrage).

## 3. Validation fonctionnelle en éditeur
- [ ] **Phase 2 (Véhicule) :** accélération, freinage, rapports, caméras (dont `Cockpit`/`Dashboard`), phares, clignotants, essuie-glaces, ABS/TCS/ESC.
- [ ] **Phase 3 (Monde) :** détection secteur, limite de vitesse et état tunnel via `UApexWorldManagerSubsystem`.
- [ ] **Phase 4 (Visuel) :** peinture carrosserie dynamique, feux émissifs, échauffement disques, `MPC_ApexEnvironment`.
- [ ] **Phase 5 (Météo) :** transitions des 5 presets météo, cycle jour/nuit, séchage progressif, projections roues, gouttes pare-brise et coupure pluie en tunnel.
- [ ] **Phase 6 (Immersion) :** trafic IA sur spline, arrêt aux feux rouges et obstacles, audio MetaSounds + isolation habitacle, HUD, menu principal et menu paramètres.
- [ ] **Phase 7 (NVIDIA / VRAM) :** exécuter `.\Scripts\Check_NVIDIA_Plugins.ps1` ; confirmer soit le fallback TSR propre, soit le bon fonctionnement des CVars NVIDIA après installation locale.

## 4. Profiling réel (RTX 5060 Ti 8 Go / Ryzen 5 5600 / 16 Go RAM)
Cible : **1920 x 1080 @ 60 FPS** (`<= 16,6 ms`), VRAM totale **<= 7,2 Go**.
- [ ] Relever `stat unit`, `stat gpu`, `stat streaming` et `stat memory` sur 4 scénarios : clair midi, pluie forte jour, nuit ville, tunnel montagne.
- [ ] Vérifier la stabilité sur 15 minutes continues sans baisse brutale de FPS ni dépassement VRAM.
- [ ] Consigner les vraies mesures (ne jamais inventer de chiffres).

## 5. Packaging Windows autonome (`.exe`)
- [ ] Lancer `.\Scripts\Package_Win64.ps1 -Configuration Development` et tester `.\Scripts\Profile_Win64.ps1 -Configuration Development -EnableUnrealInsights`.
- [ ] Lancer `.\Scripts\Package_Win64.ps1 -Configuration Shipping`.
- [ ] Tester `Builds\Win64\Shipping\Windows\ApexDrive.exe` **hors éditeur** (démarrage, menu, conduite, sauvegarde des paramètres, fermeture propre).

## 6. Publication GitHub Release (après validation complète)
1. Créer un tag annoté sur le commit validé :
```powershell
git tag -a v0.1.0-alpha -m "ApexDrive v0.1.0-alpha (UE 5.5 Win64)"
git push origin v0.1.0-alpha
```
2. Compresser le dossier autonome `Builds\Win64\Shipping\Windows\` en `.zip` et le joindre à la Release GitHub avec les vraies notes de version (configuration testée, FPS/VRAM mesurés, problèmes connus).