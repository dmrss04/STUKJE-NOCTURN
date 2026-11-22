# Builds Stukje NOCTURN (Release): VST3 + Standalone, runs the offline checks, and optionally the installer.
#   .\build.ps1              build + tests
#   .\build.ps1 -Installer   also writes dist\Stukje-NOCTURN-<version>-Windows-Setup.exe
#   .\build.ps1 -Install     also copies the VST3 into C:\Program Files\Common Files\VST3 (run as admin, close your DAW)
param([switch]$Installer, [switch]$Install)
$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot

if (-not (Test-Path build)) { cmake -B build -G "Visual Studio 17 2022" -A x64 }
cmake --build build --config Release --parallel --target StukjeNocturn_VST3 StukjeNocturn_Standalone MsRenderTest MsHostTest
if ($LASTEXITCODE -ne 0) { throw "Build failed" }

& ".\build\MsRenderTest_artefacts\Release\MsRenderTest.exe"
if ($LASTEXITCODE -ne 0) { throw "Preset render test failed" }
& ".\build\MsHostTest_artefacts\Release\MsHostTest.exe" ".\build\StukjeNocturn_artefacts\Release\VST3\Stukje NOCTURN.vst3"
if ($LASTEXITCODE -ne 0) { throw "VST3 host test failed" }

if ($Install) {
    Copy-Item -Recurse -Force "build\StukjeNocturn_artefacts\Release\VST3\Stukje NOCTURN.vst3" "C:\Program Files\Common Files\VST3\"
    Write-Host "Installed Stukje NOCTURN.vst3"
}

if ($Installer) {
    $iscc = @("$env:LOCALAPPDATA\Programs\Inno Setup 6\ISCC.exe", "${env:ProgramFiles(x86)}\Inno Setup 6\ISCC.exe", "$env:ProgramFiles\Inno Setup 6\ISCC.exe") |
        Where-Object { Test-Path $_ } | Select-Object -First 1
    if (-not $iscc) { throw "Inno Setup 6 not found (winget install JRSoftware.InnoSetup)" }
    & $iscc /Q "installer\StukjeNocturn.iss"
    if ($LASTEXITCODE -ne 0) { throw "Installer build failed" }
    Write-Host "Installer written to dist\"
}
