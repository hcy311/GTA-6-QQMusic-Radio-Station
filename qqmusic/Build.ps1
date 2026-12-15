$ErrorActionPreference='Stop'
Set-Location -LiteralPath $PSScriptRoot
$asi=(Resolve-Path 'package\GTA6-Custom-Radio\plugins\gta6-custom-radio.asi').Path
if((Get-FileHash -LiteralPath $asi).Hash -ne '3B72E75815F06E4D7E5F2F53D0269DE8FDBC92FA1B2060E0DF2EC1221BE5D9A4'){throw 'Expected upstream v1.7.3'}
$original=[IO.File]::ReadAllBytes($asi)
$bytes=$original.Clone()
# Only change the complete, null-terminated player names in the pinned release.
# Do not rename INI keys, the source id, exports, or the helper transport.
function Set-PlayerName($encoding,[string]$old,[string]$new){
    $width=$encoding.GetByteCount('a')
    $data=$encoding.GetString($original)
    $match=[regex]::Matches($data,([regex]::Escape($old)+'\x00'))
    if($match.Count -ne 1 -or $old.Length -ne $new.Length){throw "Incompatible release: $old"}
    $index=$match[0].Index*$width
    if($original[$index-1] -or ($width -eq 2 -and $original[$index-2])){throw "Unexpected prefix: $old"}
    $encoding.GetBytes($new).CopyTo($bytes,$index)
    Write-Output "$old -> $new ($($encoding.WebName))"
}
$w=[Text.Encoding]::Unicode
Set-PlayerName $w 'spotify' 'qqmusic'
Set-PlayerName $w 'spotify.exe' 'qqmusic.exe'
Set-PlayerName $w 'Spotify.exe' 'QQMusic.exe'
Set-PlayerName $w 'Spotify' 'QQMusic'
Set-PlayerName ([Text.Encoding]::ASCII) 'Spotify' 'QQMusic'
# WheelSeek uses unsigned trigger > threshold. 255 disables just the two trigger inputs.
foreach($i in 0x644B0,0x644B9){if($bytes[$i] -ne 30){throw "Trigger version mismatch"};$bytes[$i]=255}
# Keep wheel visibility during gaps; button release and hidden HUD still close immediately.
if([BitConverter]::ToUInt32($bytes,0x73712) -ne 120){throw "Wheel version mismatch"}
[BitConverter]::GetBytes([int]400).CopyTo($bytes,0x73712)
$out=Join-Path $PSScriptRoot 'build'
$null=[IO.Directory]::CreateDirectory($out)
$dest=Join-Path $out 'gta6-custom-radio.asi'
[IO.File]::WriteAllBytes($dest,$bytes)
Get-FileHash -LiteralPath $dest|Format-List
