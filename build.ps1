# AuraCat Engine Build Script
param(
    [string]$Configuration = "Debug",
    [switch]$Clean = $false
)

Write-Host "Building AuraCat Engine..." -ForegroundColor Green

try {
    # Create build directory if it doesn't exist
    if (!(Test-Path -Path "build")) {
        New-Item -ItemType Directory -Name "build"
    }
    
    Set-Location "build"
    
    # Clean previous builds if requested
    if ($Clean) {
        Write-Host "Cleaning previous build..." -ForegroundColor Yellow
        cmake --build . --target clean
    }
    
    # Configure the project
    Write-Host "Configuring project with CMake..." -ForegroundColor Cyan
    cmake .. -DCMAKE_BUILD_TYPE=$Configuration
    
    # Build the project
    Write-Host "Building project..." -ForegroundColor Cyan
    cmake --build . --config $Configuration
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "Build completed successfully!" -ForegroundColor Green
        Write-Host "Executable is located at: build/bin/AuraCatEngine.exe" -ForegroundColor Yellow
    } else {
        throw "Build failed with exit code $LASTEXITCODE"
    }
}
catch {
    Write-Host "Error occurred during build:" -ForegroundColor Red
    Write-Host $_.Exception.Message -ForegroundColor Red
    exit 1
}
finally {
    Set-Location ".."
}