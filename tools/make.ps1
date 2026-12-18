param(
    [ValidateSet('us','eu')][string]$Version = 'us',
    [ValidateRange(1,256)][int]$Jobs = [Math]::Min([Environment]::ProcessorCount, 4),
    [switch]$Rebuild,
    [switch]$VerboseBuild,
    [switch]$Docker
)

$ErrorActionPreference = 'Stop'
if ($Docker) {
    & docker exec bh-container make "-j$Jobs" QUIET=1 "VERSION=$($Version.ToLower())"
    if ($LASTEXITCODE -ne 0) { throw "Docker build failed (exit $LASTEXITCODE)." }
    return
}

. (Join-Path $PSScriptRoot 'windows-common.ps1')
$buildArgs = @('build', '--version', $Version.ToLower(), '--jobs', "$Jobs")
if ($Rebuild) { $buildArgs += '--rebuild' }
if (-not $VerboseBuild) { $buildArgs += '--quiet' }
Invoke-NativeBuild -BuildArguments $buildArgs
