param([string]$Configuration = "Release",
      [string]$Platform = "x64")

$ErrorActionPreference = "Stop"

$RootDir = Split-Path -Parent $PSScriptRoot
$ProjectName = "VirtualMIDIController"
$BuildDir = Join-Path $RootDir "Builds"

Write-Host "======================================"
Write-Host " Building $ProjectName ($Configuration)"
Write-Host "======================================"

# Find the generated Visual Studio solution
$Solutions = @(Get-ChildItem -Path $BuildDir -Filter "*.sln" -Recurse)

if ($Solutions.Count -ne 1) 
{
    throw "Expected exactly one Visual Studio solution in Builds/. Found $($Solutions.Count)."
}

$Solution = $Solutions[0].FullName

# Check MSBuild availability
$MSBuild = Get-Command "MSBuild.exe" -ErrorAction SilentlyContinue

if (-not $MSBuild) 
{
    $MSBuild = Get-Command "msbuild.exe" -ErrorAction SilentlyContinue
}

if (-not $MSBuild) 
{
    throw "MSBuild not found. Run this script from Developer PowerShell for Visual Studio or add MSBuild to PATH."
}

Write-Host "Solution: $Solution"

& $MSBuild.Source $Solution `
    /m `
    "/p:Configuration=$Configuration" `
    "/p:Platform=$Platform"

if ($LASTEXITCODE -ne 0) 
{
    throw "MSBuild failed with exit code $LASTEXITCODE"
}

# Locate the generated executable.
$Executables = @(Get-ChildItem -Path $BuildDir -Filter "$ProjectName.exe" -Recurse)

if ($Executables.Count -eq 0) 
{
    throw "Build completed but $ProjectName.exe was not found."
}

Write-Host ""
Write-Host "Build successful:"
$Executables | ForEach-Object { Write-Host $_.FullName }
