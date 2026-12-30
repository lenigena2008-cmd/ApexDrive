$ErrorActionPreference = "Stop"

$ProjectRoot = Split-Path -Parent $PSScriptRoot
Write-Host "=== Audit integrite ApexDrive ===" -ForegroundColor Cyan
Write-Host "Racine : $ProjectRoot"

$MissingCount = 0
$WarningCount = 0

function Test-RequiredFile {
    param([string]$RelPath)
    $Full = Join-Path $ProjectRoot $RelPath
    if (Test-Path -LiteralPath $Full) {
        Write-Host ("[OK] {0}" -f $RelPath) -ForegroundColor Green
    } else {
        Write-Host ("[MISSING] {0}" -f $RelPath) -ForegroundColor Red
        $script:MissingCount++
    }
}

# 1. Fichier .uproject
$UProjectPath = Join-Path $ProjectRoot "ApexDrive.uproject"
if (Test-Path -LiteralPath $UProjectPath) {
    try {
        $UProj = Get-Content -LiteralPath $UProjectPath -Raw | ConvertFrom-Json
        $HasModule = $false
        if ($UProj.Modules) {
            foreach ($M in $UProj.Modules) {
                if ($M.Name -eq "ApexDrive") { $HasModule = $true }
            }
        }
        if ($HasModule) {
            Write-Host ("[OK] ApexDrive.uproject (EngineAssociation: {0})" -f $UProj.EngineAssociation) -ForegroundColor Green
        } else {
            Write-Host "[WARN] Module ApexDrive absent de ApexDrive.uproject" -ForegroundColor Yellow
            $WarningCount++
        }
    } catch {
        Write-Host ("[MISSING/INVALID] Impossible de parser ApexDrive.uproject : {0}" -f $_.Exception.Message) -ForegroundColor Red
        $MissingCount++
    }
} else {
    Write-Host "[MISSING] ApexDrive.uproject" -ForegroundColor Red
    $MissingCount++
}

# 2. Fichiers cles des Phases 1 a 8
$RequiredFiles = @(
    "LICENSE",
    "README.md",
    "Config\DefaultEngine.ini",
    "Source\ApexDrive\ApexDrive.Build.cs",
    "Source\ApexDrive\Core\ApexGameInstance.h",
    "Source\ApexDrive\Core\ApexGameInstance.cpp",
    "Source\ApexDrive\Core\ApexGameMode.cpp",
    "Source\ApexDrive\Core\ApexGameUserSettings.h",
    "Source\ApexDrive\Core\ApexGameUserSettings.cpp",
    "Source\ApexDrive\Vehicle\ApexSportsCarPawn.h",
    "Source\ApexDrive\Vehicle\ApexVehicleTypes.h",
    "Source\ApexDrive\World\ApexWorldManagerSubsystem.h",
    "Source\ApexDrive\World\ApexRoadSplineActor.h",
    "Source\ApexDrive\World\ApexWorldTypes.h",
    "Source\ApexDrive\Visual\ApexVisualDirectorActor.h",
    "Source\ApexDrive\Visual\ApexVehicleMaterialComponent.h",
    "Source\ApexDrive\Visual\ApexVehicleMaterialComponent.cpp",
    "Source\ApexDrive\Visual\ApexVisualTypes.h",
    "Source\ApexDrive\Weather\ApexWeatherTypes.h",
    "Source\ApexDrive\Weather\ApexWeatherDirectorActor.h",
    "Source\ApexDrive\Weather\ApexWeatherDirectorActor.cpp",
    "Source\ApexDrive\Weather\ApexVehicleWeatherEffectsComponent.h",
    "Source\ApexDrive\Weather\ApexVehicleWeatherEffectsComponent.cpp",
    "Source\ApexDrive\Traffic\ApexTrafficTypes.h",
    "Source\ApexDrive\Traffic\ApexTrafficLightActor.h",
    "Source\ApexDrive\Traffic\ApexTrafficLightActor.cpp",
    "Source\ApexDrive\Traffic\ApexTrafficVehicleActor.h",
    "Source\ApexDrive\Traffic\ApexTrafficVehicleActor.cpp",
    "Source\ApexDrive\Traffic\ApexTrafficManagerActor.h",
    "Source\ApexDrive\Traffic\ApexTrafficManagerActor.cpp",
    "Source\ApexDrive\Audio\ApexVehicleAudioComponent.h",
    "Source\ApexDrive\Audio\ApexVehicleAudioComponent.cpp",
    "Source\ApexDrive\UI\ApexHUD.h",
    "Source\ApexDrive\UI\ApexHUD.cpp",
    "Source\ApexDrive\UI\ApexHUDWidget.h",
    "Source\ApexDrive\UI\ApexHUDWidget.cpp",
    "Source\ApexDrive\UI\ApexSettingsWidget.h",
    "Source\ApexDrive\UI\ApexSettingsWidget.cpp",
    "Source\ApexDrive\UI\ApexMainMenuWidget.h",
    "Source\ApexDrive\UI\ApexMainMenuWidget.cpp",
    "Source\ApexDrive\Graphics\ApexGraphicsTypes.h",
    "Source\ApexDrive\Graphics\ApexNVIDIASubsystem.h",
    "Source\ApexDrive\Graphics\ApexNVIDIASubsystem.cpp",
    "Scripts\Package_Win64.ps1",
    "Scripts\Check_NVIDIA_Plugins.ps1",
    "Scripts\Profile_Win64.ps1",
    "Scripts\Verify_Repo_Integrity.ps1",
    "Docs\BUILD_WINDOWS_EXE.md",
    "Docs\WEATHER_AND_DAYNIGHT.md",
    "Docs\TRAFFIC_AUDIO_UI_SETUP.md",
    "Docs\NVIDIA_OPTIMIZATION_AND_PROFILING.md",
    "Docs\ARCHITECTURE.md",
    "Docs\THIRD_PARTY_AND_ASSETS.md",
    "Docs\QA_AND_RELEASE_CHECKLIST.md"
)

Write-Host "`nVerification des fichiers cles :" -ForegroundColor Cyan
foreach ($Item in $RequiredFiles) {
    Test-RequiredFile -RelPath $Item
}

# 3. Verification des classes dans DefaultEngine.ini
$EngineIniPath = Join-Path $ProjectRoot "Config\DefaultEngine.ini"
if (Test-Path -LiteralPath $EngineIniPath) {
    $IniText = Get-Content -LiteralPath $EngineIniPath -Raw
    $Patterns = @(
        "ApexGameUserSettings",
        "ApexGameMode",
        "ApexGameInstance",
        "DefaultGraphicsRHI_DX12",
        "PCD3D_SM6"
    )
    Write-Host "`nVerification DefaultEngine.ini :" -ForegroundColor Cyan
    foreach ($P in $Patterns) {
        if ($IniText -match [regex]::Escape($P)) {
            Write-Host ("[OK] {0}" -f $P) -ForegroundColor Green
        } else {
            Write-Host ("[WARN] Entree absente : {0}" -f $P) -ForegroundColor Yellow
            $WarningCount++
        }
    }
}

# 4. Decompte des sources par module
Write-Host "`nDecompte Source/ApexDrive/ :" -ForegroundColor Cyan
$Modules = @("Core", "Vehicle", "World", "Visual", "Weather", "Traffic", "Audio", "UI", "Graphics")
foreach ($Mod in $Modules) {
    $ModDir = Join-Path $ProjectRoot "Source\ApexDrive\$Mod"
    if (Test-Path -LiteralPath $ModDir) {
        $CountH = @(Get-ChildItem -Path $ModDir -Filter "*.h" -File).Count
        $CountCpp = @(Get-ChildItem -Path $ModDir -Filter "*.cpp" -File).Count
        Write-Host (" - {0,-10} : {1} .h / {2} .cpp" -f $Mod, $CountH, $CountCpp)
    } else {
        Write-Host (" - {0,-10} : DOSSIER ABSENT" -f $Mod) -ForegroundColor Yellow
        $WarningCount++
    }
}

# 5. Verification de fichiers temporaires UE suivis par Git
Write-Host "`nVerification artefacts temporaires suivis par Git :" -ForegroundColor Cyan
$TrackedJunk = @()
if (Get-Command git -ErrorAction SilentlyContinue) {
    Push-Location $ProjectRoot
    try {
        $Files = @(git ls-files)
        $TrackedJunk = @($Files | Where-Object { $_ -match '^(Binaries|Intermediate|Saved|DerivedDataCache|Builds|\.vs)/|\.sln$' })
    } finally {
        Pop-Location
    }
}
if ($TrackedJunk.Count -gt 0) {
    Write-Host ("[WARN] {0} fichier(s) temporaire(s) suivi(s) par Git :" -f $TrackedJunk.Count) -ForegroundColor Yellow
    $TrackedJunk | Select-Object -First 10 | ForEach-Object { Write-Host ("   " + $_) -ForegroundColor Yellow }
    $WarningCount++
} else {
    Write-Host "[OK] Aucun dossier temporaire lourd suivi par Git." -ForegroundColor Green
}

# 6. Etat Plugins/
$PluginsDir = Join-Path $ProjectRoot "Plugins"
if (-not (Test-Path -LiteralPath $PluginsDir)) {
    Write-Host "`n[INFO] Dossier Plugins/ absent (fallback TSR actif - normal avant installation locale NVIDIA)." -ForegroundColor Cyan
} else {
    Write-Host "`n[INFO] Dossier Plugins/ detecte : lance .\Scripts\Check_NVIDIA_Plugins.ps1 pour le detail." -ForegroundColor Cyan
}

Write-Host "`n=== Resume audit : $MissingCount manquant(s), $WarningCount avertissement(s) ===" -ForegroundColor Cyan
if ($MissingCount -gt 0) {
    exit 1
}
exit 0