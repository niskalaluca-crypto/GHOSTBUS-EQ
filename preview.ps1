[CmdletBinding()]
param(
    [string] $BuildDirectory = "build",
    # Leave blank to use CMake's default generator. For a predictable VS 2022
    # x64 build, pass -Generator "Visual Studio 17 2022".
    [string] $Generator = ""
)

$ErrorActionPreference = "Stop"
$repoRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$buildPath = Join-Path $repoRoot $BuildDirectory

function Invoke-CMake {
    param([string[]] $Arguments)
    & cmake @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "CMake failed with exit code $LASTEXITCODE."
    }
}

Push-Location $repoRoot
try {
    $configureArgs = @("-S", $repoRoot, "-B", $buildPath)
    if ($Generator) {
        $configureArgs += @("-G", $Generator)
        if ($Generator -like "Visual Studio*") {
            $configureArgs += @("-A", "x64")
        }
    }

    Write-Host "Configuring GHOSTBUS EQ..." -ForegroundColor Cyan
    Invoke-CMake $configureArgs

    Write-Host "Building the Standalone preview (Release)..." -ForegroundColor Cyan
    Invoke-CMake @("--build", $buildPath, "--config", "Release", "--target", "GHOSTBUS_EQ_Standalone")

    # JUCE's exact executable filename can depend on generator and platform.
    # Search only inside a Standalone artefact directory to avoid launching the
    # VST3 helper executable by mistake.
    $app = Get-ChildItem -Path $buildPath -Recurse -File -Filter "*.exe" |
        Where-Object { $_.FullName -match "[\\/]Standalone[\\/]" } |
        Sort-Object @{ Expression = { if ($_.Name -eq "GHOSTBUS_EQ_Standalone.exe") { 0 } else { 1 } } }, FullName |
        Select-Object -First 1

    if (-not $app) {
        throw "Build succeeded, but no Standalone .exe was found beneath '$buildPath'. Inspect the CMake build output and artefact directory."
    }

    Write-Host "Launching preview: $($app.FullName)" -ForegroundColor Green
    Start-Process -FilePath $app.FullName -WorkingDirectory $app.DirectoryName
}
finally {
    Pop-Location
}
