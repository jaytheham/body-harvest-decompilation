param([Parameter(Mandatory)][string[]]$Name)

$ErrorActionPreference = 'Stop'
Set-Location (Join-Path $PSScriptRoot '../../..')
foreach ($candidate in $Name) {
    $patch = Join-Path $PSScriptRoot "patches/$candidate.patch"
    git apply -- $patch
    if ($LASTEXITCODE -ne 0) { throw "Could not apply $candidate" }
    try {
        & (Join-Path $PSScriptRoot measure.ps1) -Name $candidate -BuildOnly
    } finally {
        git apply -R -- $patch
        if ($LASTEXITCODE -ne 0) { throw "Could not reverse $candidate" }
    }
}
