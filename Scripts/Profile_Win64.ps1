param(
    [ValidateSet("Development", "Shipping")]
    [string]$Configuration = "Development",
    [switch]$EnableUnrealInsights
)

$ErrorActionPreference = "Stop"

$ProjectRoot = Split-Path -Parent $PSScriptRoot
$ExePath = Join-Path $ProjectRoot "Builds\Win64\$Configuration\Windows\ApexDrive.exe"

if (-not (Test-Path $ExePath)) {
    throw "Executable introuvable : $ExePath. Lance d'abord .\Scripts\Package_Win64.ps1 -Configuration $Configuration"
}

$ArgsList = @("-ResX=1920", "-ResY=1080", "-Windowed", "-log")
if ($EnableUnrealInsights) {
    $ArgsList += "-trace=cpu,gpu,frame,memory,bookmark"
    $ArgsList += "-statnamedevents"
    Write-Host "Capture Unreal Insights activee (ouvrez UnrealInsights.exe pour analyser le .utrace)." -ForegroundColor Cyan
}

Write-Host "Lancement de $ExePath $($ArgsList -join ' ')" -ForegroundColor Green
Start-Process -FilePath $ExePath -ArgumentList $ArgsList