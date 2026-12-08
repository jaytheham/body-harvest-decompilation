param(
    [Parameter(Mandatory=$false)]
    [ValidateSet('us','eu', IgnoreCase=$true)]
    [string]$Version = 'us',
    # Extract the model and texture segments (intro_models onwards) as one bin each: much faster to extract and build.
    [switch]$Fast,
    [switch]$Docker
)

$ErrorActionPreference = 'Stop'
if ($Docker) {
    & docker exec bh-container test -f /bh/bh.$($Version.ToLower()).yaml
    if ($LASTEXITCODE -ne 0) { throw 'bh-container is not mounted at the repository root. Restart it using StartContainer.ps1.' }
    & docker exec bh-container make $(if ($Fast) { 'extract-fast' } else { 'extract' }) "VERSION=$($Version.ToLower())"
    if ($LASTEXITCODE -ne 0) { throw "Docker extraction failed (exit $LASTEXITCODE)." }
    return
}

. (Join-Path $PSScriptRoot 'windows-common.ps1')
$extractArgs = @('extract', '--version', $Version.ToLower())
if ($Fast) { $extractArgs += '--fast' }
Invoke-NativeBuild -BuildArguments $extractArgs
