# Générer l'application Windows autonome (`ApexDrive.exe`)

ApexDrive est déjà configuré comme une **application native Windows 11 64-bit (DirectX 12 SM6)** sans dépendance à Unreal Editor pour jouer.

## Prérequis (une seule fois)
1. **Unreal Engine 5.5** installé via Epic Games Launcher.
2. **Visual Studio 2022** avec la charge de travail *Développement de jeux en C++* et le Windows 11 SDK.
3. Au moins **une carte** enregistrée dans `Content/Maps/` (ex. `L_TestProvingGround.umap` ou `L_ValDArdenne.umap`).

## Compiler et exporter le `.exe`
Ouvre **PowerShell** dans `C:\Users\lenig\Projects\ApexDrive` :

### Version test rapide (Development)
```powershell
.\Scripts\Package_Win64.ps1 -Configuration Development
```

### Version finale légère et rapide (Shipping)
```powershell
.\Scripts\Package_Win64.ps1 -Configuration Shipping
```

*(Si Unreal Engine 5.5 est installé ailleurs que `C:\Program Files\Epic Games\UE_5.5`, ajoute `-UEPath "D:\TonChemin\UE_5.5"`.)*

## Lancer le jeu
À la fin du script, double-clique sur :
`Builds\Win64\Shipping\Windows\ApexDrive.exe` (ou `Development\Windows\ApexDrive.exe`).

Tu peux ensuite créer un raccourci sur le Bureau ou partager tout le dossier `Windows\` (les prérequis DirectX / VC++ sont inclus grâce à `-prereqs`).

## Astuce Git
Le dossier `Builds/` est déjà ignoré dans `.gitignore` pour ne pas saturer le dépôt GitHub avec des fichiers binaires géants. Pour distribuer une version testable, utilise plutôt les **GitHub Releases**.