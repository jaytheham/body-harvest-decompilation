param(
    [ValidateSet('us','eu')][string]$Version = 'us',
    [ValidateRange(1,256)][int]$Jobs = [Math]::Min([Environment]::ProcessorCount, 4),
    [string[]]$Define = @(),
    [switch]$Rebuild,
    [switch]$VerboseBuild,
    [switch]$Docker
)

$ErrorActionPreference = 'Stop'
if ($Define.Count -and $Docker) {
    throw 'Extra C defines require the native build.'
}
if ($Docker) {
    & docker exec bh-container make "-j$Jobs" QUIET=1 "VERSION=$($Version.ToLower())"
    if ($LASTEXITCODE -ne 0) { throw "Docker build failed (exit $LASTEXITCODE)." }
    return
}

. (Join-Path $PSScriptRoot 'windows-common.ps1')
$buildArgs = @('build', '--version', $Version.ToLower(), '--jobs', "$Jobs")
foreach ($definition in ($Define -split ',')) { $buildArgs += @('--define', $definition) }
if ($Rebuild) { $buildArgs += '--rebuild' }
if (-not $VerboseBuild) { $buildArgs += '--quiet' }
Invoke-NativeBuild -BuildArguments $buildArgs
