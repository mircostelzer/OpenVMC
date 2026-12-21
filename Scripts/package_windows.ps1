param([Parameter(Mandatory = $true)]
      [string]$Version)


$ErrorActionPreference = "Stop"

$RootDir = Split-Path -Parent $PSScriptRoot
$ProjectName = "VirtualMIDIController"
$BuildDir = Join-Path $RootDir "Builds"
$DistDir = Join-Path $RootDir "Dist"

$Executables = @(
    Get-ChildItem -Path $BuildDir -Filter "$ProjectName.exe" -Recurse |
    Sort-Object LastWriteTime -Descending
)

if ($Executables.Count -eq 0) 
{
    throw "Executable not found. Run build-windows.ps1 first."
}

# Recreate the package directory
$Executable = $Executables[0]
$OutputDir = Join-Path $DistDir "$ProjectName-windows-x64"
$Archive = Join-Path $DistDir "$ProjectName-$Version-windows-x64.zip"

if (Test-Path $OutputDir) 
{
    Remove-Item $OutputDir -Recurse -Force
}

New-Item -ItemType Directory -Path $OutputDir -Force | Out-Null
Copy-Item $Executable.FullName $OutputDir

# Include DLLs, docs and required external resources
Get-ChildItem -Path $Executable.DirectoryName -Filter "*.dll" |
ForEach-Object 
{
    Copy-Item $_.FullName $OutputDir
}

foreach ($File in @("README.md", "LICENSE")) 
{
    $Source = Join-Path $RootDir $File

    if (Test-Path $Source) 
    {
        Copy-Item $Source $OutputDir
    }
}

$Resources = Join-Path $RootDir "Resources"

if (Test-Path $Resources) 
{
    Copy-Item $Resources $OutputDir -Recurse
}

if (Test-Path $Archive) {
Remove-Item $Archive -Force
}

# Create the archive
Compress-Archive -Path "$OutputDir*" -DestinationPath $Archive

Write-Host ""
Write-Host "Windows package created:"
Write-Host $Archive