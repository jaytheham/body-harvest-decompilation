# SummerCart64 bridge: lets the Linux dev shell (which cannot see USB) drive the cart.
# Start once on Windows (double-click tools\sc64-bridge.cmd). It polls
# tools\windows\sc64\bridge\*.req.json and writes <id>.out.txt + <id>.done.json.
#
# Request JSON: {"action":"deployer","args":["upload","build.eu\\bh.eu.z64"],"timeout":60}
#               {"action":"build","version":"eu","defines":["SC64_PROFILE"],"timeout":900}
#               {"action":"power","state":"on|off|status"}
#               {"action":"stop"}
# Paths in args are relative to the repo root. Long-running commands (e.g. "debug")
# are killed after "timeout" seconds; their output up to then is kept.
#
# The cart's USB port can only be open in one program. While a deployer command runs, the Xbox
# relay (tools\sc64-xbox.ps1) closes the port and then carries on by itself. The two agree through
# a named mutex, held by whichever is using the port, and an event that asks the relay for it.
# Windows releases the mutex if either program is closed, so nothing gets stuck.
$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent $PSScriptRoot
$deployer = Join-Path $repo 'tools\windows\sc64\sc64deployer.exe'
$dir = Join-Path $repo 'tools\windows\sc64\bridge'
New-Item -ItemType Directory -Force $dir | Out-Null
$blocked = @('firmware', 'update')
$portMutex = [Threading.Mutex]::new($false, 'Local\SC64Port')
$portRequest = [Threading.EventWaitHandle]::new($false, [Threading.EventResetMode]::ManualReset, 'Local\SC64PortRequest')

function Enter-Port {
    $null = $portRequest.Set()
    try {
        try { $owned = $portMutex.WaitOne(10000) }
        catch [Threading.AbandonedMutexException] { $owned = $true } # the relay was closed while using it
    } finally { $null = $portRequest.Reset() }
    if (-not $owned) { throw 'the Xbox relay did not release the cart within 10 seconds' }
}

Write-Host "SC64 bridge watching $dir (Ctrl+C to stop)"

function Invoke-Logged($exe, [string[]]$argList, $outFile, $timeout) {
    $quoted = $argList | ForEach-Object { if ($_ -match '[\s"]') { '"' + ($_ -replace '"', '\"') + '"' } else { $_ } }
    $errFile = "$outFile.err"
    $p = Start-Process -FilePath $exe -ArgumentList ($quoted -join ' ') -WorkingDirectory $repo `
        -RedirectStandardOutput $outFile -RedirectStandardError $errFile -NoNewWindow -PassThru
    $null = $p.Handle  # cache handle so ExitCode is available
    $timedOut = -not $p.WaitForExit([int]$timeout * 1000)
    if ($timedOut) { try { $p.Kill() } catch {} ; $p.WaitForExit() }
    if (Test-Path $errFile) { Get-Content $errFile -Raw | Add-Content $outFile; Remove-Item $errFile }
    return @{ exitCode = $p.ExitCode; timedOut = $timedOut }
}

while ($true) {
    foreach ($req in Get-ChildItem $dir -Filter '*.req.json' | Sort-Object Name) {
        $id = $req.Name -replace '\.req\.json$', ''
        $out = Join-Path $dir "$id.out.txt"
        $done = Join-Path $dir "$id.done.json"
        $started = Get-Date
        try {
            $r = Get-Content $req.FullName -Raw | ConvertFrom-Json
            Remove-Item $req.FullName
            $timeout = if ($r.timeout) { $r.timeout } else { 60 }
            Write-Host "[$($started.ToString('HH:mm:ss'))] $id $($r.action) $($r.args -join ' ')"
            switch ($r.action) {
                'deployer' {
                    if ($blocked -contains $r.args[0]) { throw "subcommand '$($r.args[0])' not allowed via bridge" }
                    Enter-Port
                    try { $res = Invoke-Logged $deployer ([string[]]$r.args) $out $timeout }
                    finally { $portMutex.ReleaseMutex() }
                }
                'build' {
                    $a = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', (Join-Path $repo 'tools\make.ps1'), '-Version', $r.version)
                    if ($r.defines) { $a += '-Define'; $a += ($r.defines -join ',') }
                    $res = Invoke-Logged 'powershell.exe' $a $out $timeout
                }
                'power' {
                    # N64 power through the smart plug (tools/tuya_plug.py; needs the PC's local network).
                    if (@('on', 'off', 'status') -notcontains $r.state) { throw "power state must be on, off or status" }
                    $res = Invoke-Logged 'py' @((Join-Path $repo 'tools\tuya_plug.py'), $r.state) $out $timeout
                }
                'stop' { @{ exitCode = 0 } | ConvertTo-Json | Set-Content $done; Write-Host 'stopping'; exit 0 }
                default { throw "unknown action '$($r.action)'" }
            }
        } catch {
            "$_" | Add-Content $out
            $res = @{ exitCode = -1; timedOut = $false }
        }
        $res.seconds = [math]::Round(((Get-Date) - $started).TotalSeconds, 1)
        $res | ConvertTo-Json | Set-Content $done
    }
    Start-Sleep -Milliseconds 300
}
