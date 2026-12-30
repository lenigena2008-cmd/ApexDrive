$ErrorActionPreference = "Stop"

$ProjectRoot = Split-Path -Parent $PSScriptRoot
$UProjectPath = Join-Path $ProjectRoot "ApexDrive.uproject"
$PluginsDir = Join-Path $ProjectRoot "Plugins"

if (-not (Test-Path $UProjectPath)) {
    throw "ApexDrive.uproject introuvable dans $ProjectRoot"
}

$UProject = Get-Content $UProjectPath -Raw | ConvertFrom-Json
$TargetEngine = $UProject.EngineAssociation
Write-Host "Version Unreal cible du projet : $TargetEngine" -ForegroundColor Cyan

if (-not (Test-Path $PluginsDir)) {
    Write-Host "Aucun dossier Plugins/ trouve. Fallback TSR actif." -ForegroundColor Yellow
    exit 0
}

$UPlugins = Get-ChildItem -Path $PluginsDir -Recurse -Filter "*.uplugin" -ErrorAction SilentlyContinue
if (-not $UPlugins) {
    Write-Host "Aucun fichier .uplugin trouve dans Plugins/." -ForegroundColor Yellow
    Write-Host "Telechargez les plugins officiels NVIDIA (DLSS / Streamline / Reflex) compatibles UE $TargetEngine." -ForegroundColor Yellow
    exit 0
}

Write-Host "`nPlugins detectes :" -ForegroundColor Green
foreach ($File in $UPlugins) {
    $Json = Get-Content $File.FullName -Raw | ConvertFrom-Json
    $Eng = if ($Json.EngineVersion) { $Json.EngineVersion } else { "non specifie" }
    $Match = if ($Eng -like "$TargetEngine*") { "OK" } else { "A VERIFIER" }
    Write-Host (" - {0} | Version plugin: {1} | EngineVersion: {2} [{3}]" -f $File.BaseName, $Json.VersionName, $Eng, $Match)
}