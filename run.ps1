<#
Simple runner for the CartoonCow project (Windows PowerShell).
Usage:
  .\run.ps1            # builds (Release) if needed and runs build\Release\CartoonCow.exe
  .\run.ps1 -Config Debug
#>
param(
    [string]$Config = "Release",
    [switch]$ForceBuild
)

$exe = Join-Path $PSScriptRoot ("build\$Config\CartoonCow.exe")
$buildDir = Join-Path $PSScriptRoot "build"

function BuildIfNeeded {
    param($cfg)
    if ($ForceBuild -or -not (Test-Path $exe)) {
        Write-Host "Building project (Config=$cfg)..."
        $cmakeCmd = "cmake --build `"$buildDir`" --config $cfg"
        $proc = Start-Process -FilePath powershell -ArgumentList "-NoProfile","-Command",$cmakeCmd -Wait -NoNewWindow -PassThru
        if ($proc.ExitCode -ne 0) {
            Write-Error "Build failed (exit $($proc.ExitCode)). See output above.";
            exit $proc.ExitCode
        }
    } else {
        Write-Host "Found existing executable: $exe"
    }
}

# ensure build dir exists
if (-not (Test-Path $buildDir)) {
    Write-Host "Configuring CMake (creating build directory)..."
    $cfgCmd = "cmake -S `"$PSScriptRoot`" -B `"$buildDir`""
    $proc = Start-Process -FilePath powershell -ArgumentList "-NoProfile","-Command",$cfgCmd -Wait -NoNewWindow -PassThru
    if ($proc.ExitCode -ne 0) { Write-Error "CMake configure failed."; exit $proc.ExitCode }
}

BuildIfNeeded -cfg $Config

if (-not (Test-Path $exe)) {
    Write-Error "Executable not found at $exe"; exit 1
}

Write-Host "Running: $exe" -ForegroundColor Green
# Run the exe in the current console and wait
& $exe
$exitCode = $LASTEXITCODE
Write-Host "Program exited with code $exitCode"
exit $exitCode
