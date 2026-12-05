#!/usr/bin/env pwsh
# Build watcher for agents that cannot run the Windows toolchain themselves.
# Run it in a terminal and leave it open:
#   powershell -ExecutionPolicy Bypass -File .\tools\agent-watch.ps1
#
# An agent drops .agent/queue/<id>.req containing one line, e.g.
#   make
#   make -NonMatching
#   make -Version eu -Rebuild
#   extract
#   diff func_80092ADC_A1A8C func_80092BBC_A1B6C --show=target
# The watcher runs the matching tools\*.ps1 script, writes all output to
# .agent/out/<id>.log, then writes the exit code to .agent/out/<id>.done.
# Only extract / make / diff are accepted, and arguments are restricted to
# [-A-Za-z0-9_=.] so a request file cannot run arbitrary commands.
param([int]$PollMs = 500, [int]$KeepResults = 50)

$ErrorActionPreference = 'Stop'
$root  = Split-Path $PSScriptRoot -Parent
$agent = Join-Path $root '.agent'
$queue = Join-Path $agent 'queue'
$out   = Join-Path $agent 'out'
New-Item -ItemType Directory -Force -Path $queue, $out | Out-Null

$scripts = @{ extract = 'extract.ps1'; make = 'make.ps1'; diff = 'diff.ps1' }
$hostExe = (Get-Process -Id $PID).Path
$heartbeat = Join-Path $agent 'heartbeat'
$lastBeat = [datetime]::MinValue

Write-Host "Watching $queue  (Ctrl+C to stop)" -ForegroundColor Cyan
while ($true) {
    if (((Get-Date) - $lastBeat).TotalSeconds -ge 10) {
        Set-Content -LiteralPath $heartbeat -Value (Get-Date -Format o) -Encoding ascii
        $lastBeat = Get-Date
    }

    $reqs = @(Get-ChildItem -LiteralPath $queue -Filter '*.req' -File -ErrorAction SilentlyContinue | Sort-Object Name)
    foreach ($req in $reqs) {
        $id = $req.BaseName
        try { $text = [IO.File]::ReadAllText($req.FullName).Trim() } catch { continue }
        Remove-Item -LiteralPath $req.FullName -Force -ErrorAction SilentlyContinue

        $log  = Join-Path $out "$id.log"
        $done = Join-Path $out "$id.done"
        $words = @($text -split '\s+' | Where-Object { $_ })
        $code = 2
        if ($words.Count -eq 0 -or -not $scripts.ContainsKey($words[0].ToLower())) {
            Set-Content -LiteralPath $log -Value "Rejected: unknown command '$text'. Allowed: $($scripts.Keys -join ', ')" -Encoding utf8
        } elseif (@($words | Select-Object -Skip 1 | Where-Object { $_ -notmatch '^[-A-Za-z0-9_=.]+$' }).Count -gt 0) {
            Set-Content -LiteralPath $log -Value "Rejected: disallowed characters in arguments: '$text'" -Encoding utf8
        } else {
            $script = Join-Path $PSScriptRoot $scripts[$words[0].ToLower()]
            $argv = @($words | Select-Object -Skip 1)
            $stamp = Get-Date -Format 'HH:mm:ss'
            Write-Host "[$stamp] $id : $text" -ForegroundColor Yellow
            $sw = [Diagnostics.Stopwatch]::StartNew()
            Push-Location $root
            # The child's stderr (compiler warnings) arrives here as error records; under 'Stop' the first one would
            # end the job. Success is decided by the exit code.
            $ErrorActionPreference = 'Continue'
            try {
                & $hostExe -NoProfile -ExecutionPolicy Bypass -File $script @argv *>&1 |
                    ForEach-Object { "$_" } | Out-File -LiteralPath $log -Encoding utf8
                $code = $LASTEXITCODE
            } catch {
                "$_" | Out-File -LiteralPath $log -Encoding utf8 -Append
                $code = 1
            } finally { Pop-Location; $ErrorActionPreference = 'Stop' }
            $colour = if ($code -eq 0) { 'Green' } else { 'Red' }
            Write-Host ("[{0}] {1} : exit {2} ({3:n1}s)" -f (Get-Date -Format 'HH:mm:ss'), $id, $code, $sw.Elapsed.TotalSeconds) -ForegroundColor $colour
        }
        Set-Content -LiteralPath $done -Value "$code" -Encoding ascii

        # prune old results
        Get-ChildItem -LiteralPath $out -Filter '*.done' -File | Sort-Object LastWriteTime -Descending |
            Select-Object -Skip $KeepResults | ForEach-Object {
                Remove-Item -LiteralPath $_.FullName, ($_.FullName -replace '\.done$', '.log') -Force -ErrorAction SilentlyContinue
            }
    }
    Start-Sleep -Milliseconds $PollMs
}
