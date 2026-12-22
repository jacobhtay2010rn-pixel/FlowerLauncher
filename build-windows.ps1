# SPDX-License-Identifier: GPL-3.0-only
param(
    [Parameter(Mandatory=$true)][string]$QtRoot,
    [string]$MicrosoftClientId = "",
    [string]$CurseForgeApiKey = "",
    [switch]$RunTests,
    [switch]$Portable
)
$ErrorActionPreference = "Stop"
Set-Location $PSScriptRoot
function Run-Step([string]$Program, [string[]]$Arguments) {
    Write-Host "Running $Program..."
    & $Program @Arguments
    if ($LASTEXITCODE -ne 0) { throw "$Program failed (exit $LASTEXITCODE)." }
}
foreach ($tool in @("git", "cmake", "ninja", "cl", "java", "javac")) {
    if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) {
        throw "Missing $tool. See the prerequisites in README.md and use the x64 Native Tools environment."
    }
}
if (-not (Test-Path "$QtRoot/lib/cmake/Qt6/Qt6Config.cmake")) {
    throw "QtRoot must point to the compatible MSVC x64 Qt installation."
}
if (-not (Test-Path ".git")) { throw "Extract the entire source ZIP including its .git directory." }
Run-Step git @("submodule", "update", "--init", "--recursive")
$env:VCPKG_ROOT = Join-Path $PSScriptRoot "cmake/vcpkg"
Run-Step cmake @("--preset", "default", "-DCMAKE_PREFIX_PATH=$QtRoot",
    "-DVCPKG_HOST_TRIPLET=x64-windows", "-DVCPKG_TARGET_TRIPLET=x64-windows",
    "-DLauncher_BUILD_PLATFORM=flower-preview", "-DLauncher_WARNING_AS_ERROR=OFF", "-DENABLE_LTO=OFF",
    "-DLauncher_MSA_CLIENT_ID=$MicrosoftClientId", "-DLauncher_CURSEFORGE_API_KEY=$CurseForgeApiKey",
    "-DLauncher_UPDATER_GITHUB_REPO=", "-DLauncher_BUILD_ARTIFACT=", "-DBUILD_TESTING=ON")
Run-Step cmake @("--build", "--preset", "default", "--config", "Release")
if ($RunTests) {
    Run-Step ctest @("--test-dir", "build", "-C", "Release", "--output-on-failure", "-E", "^example64|example$")
}
$install = Join-Path $PSScriptRoot "dist/FlowerLauncher"
Run-Step cmake @("--install", "build", "--config", "Release", "--prefix", $install)
if ($Portable) {
    Run-Step cmake @("--install", "build", "--config", "Release", "--prefix", $install, "--component", "portable")
}
Copy-Item -LiteralPath @("LICENSE", "COPYING.md", "README.md", "UPSTREAM-README.md") -Destination $install
$sourceCommit = git rev-parse HEAD
if ($LASTEXITCODE -ne 0) { throw "Could not identify the matching source." }
Set-Content -LiteralPath (Join-Path $install "SOURCE-COMMIT.txt") -Value $sourceCommit
$exe = Join-Path $install "flowerlauncher.exe"
if (-not (Test-Path $exe)) { throw "Expected executable was not found. Inspect build output." }
Write-Host "Build created: $exe"
Write-Host "Runtime verification is still required before release."
