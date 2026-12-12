param(
    [Parameter(Mandatory)][ValidatePattern('^[a-z0-9-]+$')][string]$Name,
    [int]$Frames = 120,
    [switch]$ReuseRom,
    [switch]$BuildOnly
)

$ErrorActionPreference = 'Stop'
Set-Location (Join-Path $PSScriptRoot '../../..')
$prefix = "build/terrain-2x-perf/final/$Name"
$analyzer = 'tools/ares-cpu-profiler/analyze_profile.py'
if (!$ReuseRom) {
    .\tools\make.ps1 -NonMatching
    New-Item -ItemType Directory -Force (Split-Path $prefix) | Out-Null
    foreach ($extension in 'z64', 'elf', 'map') {
        Copy-Item -LiteralPath "build/bh.us.$extension" -Destination "$prefix.$extension"
    }
}
if ($BuildOnly) { return }
$map = Get-Content -Raw -LiteralPath "$prefix.map"
$addresses = foreach ($symbol in 'D_80052A8C','gameplayMode','cpuFramePrepTime','gfxTaskLatency','alienInstances','terrainDistanceMultiplier') {
    $match = [regex]::Match($map, "(?m)^ +(?<address>0x[0-9a-f]+) +$symbol\s*$")
    if (!$match.Success) { throw "Missing symbol $symbol in $prefix.map" }
    $match.Groups['address'].Value
}
$bases = (& python $analyzer "$prefix.elf" --overlay-bases) -split '\s+'
if ($LASTEXITCODE -ne 0) { throw "Couldn't resolve overlay bases for $Name" }
$runner = 'docs/performance/2x terrain distance/run.sh'
# IPL3 stores the detected RDRAM size at 0x80000318.
& wsl.exe -d Ubuntu -- bash $runner $prefix $Frames @addresses 0x80000318 @bases
if ($LASTEXITCODE -ne 0) { throw "Profiling failed for $Name" }
if ($Frames -eq 0) { return }
& python $analyzer "$prefix.elf" $prefix --symbol-addrs symbol_addrs.us.txt `
    --md "${prefix}_report.md" --csv "${prefix}_functions.csv" --top 50 | Out-Null
if ($LASTEXITCODE -ne 0) { throw "Analysis failed for $Name" }
