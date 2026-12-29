param(
    [ValidateSet("Development", "Shipping")]
    [string]$Configuration = "Development",
    [string]$UEPath = "",
    [string]$OutputDir = ""
)

$ErrorActionPreference = "Stop"

$ProjectRoot = Split-Path -Parent $PSScriptRoot
$UProject = Join-Path $ProjectRoot "ApexDrive.uproject"
if (-not (Test-Path $UProject)) {
    throw "ApexDrive.uproject introuvable dans $ProjectRoot"
}

if ([string]::IsNullOrWhiteSpace($OutputDir)) {
    $OutputDir = Join-Path $ProjectRoot "Builds\Win64\$Configuration"
}

# Auto-detection Unreal Engine 5.5
if ([string]::IsNullOrWhiteSpace($UEPath)) {
    $Candidates = @(
        "C:\Program Files\Epic Games\UE_5.5",
        "D:\Program Files\Epic Games\UE_5.5",
        "E:\Epic Games\UE_5.5"
    )
    foreach ($C in $Candidates) {
        if (Test-Path (Join-Path $C "Engine\Build\BatchFiles\RunUAT.bat")) {
            $UEPath = $C
            break
        }
    }
}

$RunUAT = Join-Path $UEPath "Engine\Build\BatchFiles\RunUAT.bat"
if (-not (Test-Path $RunUAT)) {
    throw "RunUAT.bat introuvable. Passe le chemin exact avec: -UEPath `"C:\Chemin\Vers\UE_5.5`""
}

Write-Host "Packaging ApexDrive ($Configuration Win64)..." -ForegroundColor Cyan
Write-Host "Engine : $UEPath"
Write-Host "Output : $OutputDir"

& $RunUAT BuildCookRun `
    -project="$UProject" `
    -noP4 `
    -platform=Win64 `
    -clientconfig=$Configuration `
    -serverconfig=$Configuration `
    -cook `
    -allmaps `
    -build `
    -stage `
    -pak `
    -iostore `
    -archive `
    -archivedirectory="$OutputDir" `
    -prereqs `
    -utf8output

if ($LASTEXITCODE -ne 0) {
    throw "Le packaging a echoue (code $LASTEXITCODE)."
}

Write-Host "`nSucces ! Ton application Windows est prete dans :" -ForegroundColor Green
Write-Host "$OutputDir\Windows\ApexDrive.exe" -ForegroundColor Green