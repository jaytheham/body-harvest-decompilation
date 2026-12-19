param([string]$Port = 'COM5', [ValidateRange(0,3)][int]$Controller = 0)

$ErrorActionPreference = 'Stop'
Add-Type @'
using System;
using System.Runtime.InteropServices;

public static class Sc64Xbox {
    [StructLayout(LayoutKind.Sequential)]
    public struct State {
        public uint Packet;
        public ushort Buttons;
        public byte LeftTrigger, RightTrigger;
        public short LeftX, LeftY, RightX, RightY;
    }

    [DllImport("xinput1_4.dll")]
    public static extern uint XInputGetState(uint index, out State state);
}
'@

function Convert-Stick([int]$Value) {
    $magnitude = [Math]::Max(0, [Math]::Abs($Value) - 5000)
    return 80 + [Math]::Sign($Value) * [int][Math]::Round($magnitude * 80 / 27768)
}

function Read-Bytes([int]$Count) {
    $bytes = [byte[]]::new($Count)
    for ($offset = 0; $offset -lt $Count;) {
        $offset += $serial.Read($bytes, $offset, $Count - $offset)
    }
    return ,$bytes
}

$state = [Sc64Xbox+State]::new()
if ([Sc64Xbox]::XInputGetState($Controller, [ref]$state) -ne 0) {
    throw "Xbox controller $Controller is unavailable to XInput."
}
$serial = [IO.Ports.SerialPort]::new($Port, 115200)
$serial.ReadTimeout = 350
$serial.WriteTimeout = 350
$mapping = @{
    0x1000 = 0x8000 # A
    0x2000 = 0x4000 # B
    0x0010 = 0x1000 # Start
    0x0001 = 0x0800 # D-pad up
    0x0002 = 0x0400 # D-pad down
    0x0004 = 0x0200 # D-pad left
    0x0008 = 0x0100 # D-pad right
    0x0100 = 0x0020 # L
    0x0200 = 0x0010 # R
}
$command = [byte[]](67, 77, 68, 88, 0, 0, 0, 0, 0, 0, 0, 0)
$acknowledged = $false
$reportedInput = $false
$serial.Open()
try {
    while ($true) {
        $buttons = 0xC0
        $x = $y = 80
        if ([Sc64Xbox]::XInputGetState($Controller, [ref]$state) -eq 0) {
            foreach ($button in $mapping.Keys) {
                if ($state.Buttons -band $button) { $buttons = $buttons -bor $mapping[$button] }
            }
            if ($state.LeftTrigger -ge 30 -or $state.RightTrigger -ge 30) { $buttons = $buttons -bor 0x2000 }
            if ($state.RightX -gt 16000) { $buttons = $buttons -bor 1 }
            if ($state.RightX -lt -16000) { $buttons = $buttons -bor 2 }
            if ($state.RightY -lt -16000) { $buttons = $buttons -bor 4 }
            if ($state.RightY -gt 16000) { $buttons = $buttons -bor 8 }
            $x = Convert-Stick $state.LeftX
            $y = Convert-Stick $state.LeftY
        }
        $command[4] = $y
        $command[5] = $x
        $command[6] = $buttons -shr 8
        $command[7] = $buttons -band 255
        $serial.Write($command, 0, $command.Length)

        # The cart acknowledges the USB command, then the game echoes the pad state.
        try {
            do {
                $header = Read-Bytes 8
                $kind = [Text.Encoding]::ASCII.GetString($header, 0, 4)
                $length = ([int]$header[4] -shl 24) -bor ([int]$header[5] -shl 16) -bor ([int]$header[6] -shl 8) -bor $header[7]
                if ($length -lt 0 -or $length -gt 65536 -or $kind.Substring(0,3) -notin 'CMP','PKT','ERR') {
                    throw "Invalid SummerCart64 packet: $kind ($length bytes)"
                }
                $data = Read-Bytes $length
                if ($kind -eq 'ERRX') { throw 'SummerCart64 rejected the AUX command.' }
                $echo = $kind -eq 'PKTX' -and $length -eq 4 -and
                    $data[0] -eq $y -and $data[1] -eq $x -and
                    $data[2] -eq $command[6] -and $data[3] -eq $command[7]
            } until ($echo)
            if (!$acknowledged) {
                Write-Output 'N64 acknowledged Xbox controller input.'
                $acknowledged = $true
            }
            if (!$reportedInput -and ($buttons -ne 0xC0 -or $x -ne 80 -or $y -ne 80)) {
                Write-Output 'N64 acknowledged a button press or stick movement.'
                $reportedInput = $true
            }
        } catch [TimeoutException] {
            # The game may still be booting. Send a fresh state on the next attempt.
            $serial.DiscardInBuffer()
        }
        Start-Sleep -Milliseconds 8
    }
} finally {
    $serial.Dispose()
}
