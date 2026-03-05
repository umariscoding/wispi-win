param(
    [string]$BuildType = "Release"
)

Write-Host "Building wispi-win ($BuildType)..." -ForegroundColor Cyan

if (!(Test-Path build)) {
    New-Item -ItemType Directory -Path build | Out-Null
}

Push-Location build

Write-Host "Configuring CMake..." -ForegroundColor Yellow
& cmake -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=$BuildType ..

if ($LASTEXITCODE -ne 0) {
    Write-Host "CMake configuration failed!" -ForegroundColor Red
    Pop-Location
    exit 1
}

Write-Host "Building..." -ForegroundColor Yellow
& cmake --build . --config $BuildType --parallel

if ($LASTEXITCODE -ne 0) {
    Write-Host "Build failed!" -ForegroundColor Red
    Pop-Location
    exit 1
}

Write-Host "`nBuild complete! Output: build\$BuildType\wispi.exe" -ForegroundColor Green

Pop-Location
