# Moving in with the games moved into the new folder (the user 2026-12-12; migrate::move_games): an old folder made of
# hard links to a DOA3 game folder (no space; the game's own files are never changed), a launcher in a folder of its own,
# the move-in confirmation opened (--migrate-ask), "Move into this folder" and its yes clicked on the live window.
#   tools\launcher_move.ps1 -Bin <build folder> -Game <DOA3 game folder> -Out <folder> [-Drive X]
# Cases:
#   same:     the same drive: renamed at once; launcher.ini points at the new folder; the old one is gone.
#   cross:    another drive (a subst drive letter over a folder of -Out: another volume to the launcher): copied, checked,
#             pointed at, the old folder into the Recycle Bin (taken out again by the test: hard links only).
#   badcopy:  another drive, the old folder's default.xbe altered: the copy does not check out, is removed, the game
#             stays where it was (launcher.ini unchanged, the old folder whole).
#   stop:     another drive, the window closed part way through the copy and "Stop and close" chosen: the half-made copy
#             is removed, launcher.ini points at the old folder, which is whole.
#   notempty: the folder here holds a file: the choice is off, the old folder untouched (a picture of the confirmation).
#   nospace:  another drive with too little room (--test-free): the choice is off (a picture of the confirmation).
# Needs some 4 GB free on -Out's drive for a while (the cross copy; the bad one is removed).
param([Parameter(Mandatory = $true)][string]$Bin, [Parameter(Mandatory = $true)][string]$Game, [Parameter(Mandatory = $true)][string]$Out,
      [string]$Drive = 'X')
$ErrorActionPreference = 'Stop'
$launcher = 'XBOX OG NINJA x DOA PC Launcher.exe'
Add-Type -AssemblyName System.Drawing
Add-Type -Namespace NgbMove -Name W -MemberDefinition @'
[DllImport("user32.dll")] public static extern bool PostMessage(System.IntPtr h, uint m, System.IntPtr w, System.IntPtr l);
[DllImport("user32.dll")] public static extern bool GetClientRect(System.IntPtr h, out RECT r);
[DllImport("user32.dll")] public static extern bool PrintWindow(System.IntPtr h, System.IntPtr dc, uint flags);
[DllImport("user32.dll")] public static extern bool SetProcessDPIAware();
public struct RECT { public int L, T, R, B; }
'@
[NgbMove.W]::SetProcessDPIAware() | Out-Null
New-Item -ItemType Directory -Force $Out | Out-Null
$Out = (Resolve-Path -LiteralPath $Out).Path
$Game = (Resolve-Path -LiteralPath $Game).Path
$report = @()
function Check($what, $ok) { $script:report += ('{0}  {1}' -f $(if ($ok) { 'ok  ' } else { 'FAIL' }), $what) }

function New-Old($d, [switch]$Bad) { # an old Dead or Alive folder: its DOA3 program, the game as hard links
    New-Item -ItemType Directory -Force "$d\game_doa3" | Out-Null
    Copy-Item -LiteralPath "$Bin\Dead or Alive 3.exe" $d
    foreach ($f in Get-ChildItem -LiteralPath $Game -Recurse) {
        $t = $d + '\game_doa3' + $f.FullName.Substring($Game.Length)
        if ($f.PSIsContainer) { New-Item -ItemType Directory -Force $t | Out-Null }
        elseif ($Bad -and $f.Name -eq 'default.xbe') { Copy-Item -LiteralPath $f.FullName $t; [IO.File]::AppendAllText($t, 'x') }
        else { New-Item -ItemType HardLink -Path $t -Target $f.FullName | Out-Null }
    }
}
function New-Pkg($d) {
    New-Item -ItemType Directory -Force $d | Out-Null
    foreach ($f in $launcher, 'hayabusa.dll', 'Dead or Alive 3.exe') { Copy-Item -LiteralPath "$Bin\$f" $d }
    "[launcher]`r`nmodule=doa3`r`nlang=zh`r`n" | Set-Content -LiteralPath "$d\launcher.ini" -Encoding unicode
}
function Ini($d) { $m = Select-String -LiteralPath "$d\launcher.ini" -Pattern '^game_doa3=(.*)$' -Encoding unicode; if ($m) { $m.Matches[0].Groups[1].Value } else { '' } }
function Shot($h, $path) {
    $r = New-Object NgbMove.W+RECT
    [NgbMove.W]::GetClientRect($h, [ref]$r) | Out-Null
    $bmp = New-Object System.Drawing.Bitmap ($r.R - $r.L), ($r.B - $r.T)
    $g = [System.Drawing.Graphics]::FromImage($bmp)
    $dc = $g.GetHdc(); [NgbMove.W]::PrintWindow($h, $dc, 3) | Out-Null; $g.ReleaseHdc($dc); $g.Dispose()
    $bmp.Save($path); $bmp.Dispose()
}
function Click($h, $rect) {
    $r = New-Object NgbMove.W+RECT
    [NgbMove.W]::GetClientRect($h, [ref]$r) | Out-Null
    $sc = ($r.R - $r.L) / 1180.0
    $x = ($rect[0] + $rect[2]) / 2 * $sc; $y = ($rect[1] + $rect[3]) / 2 * $sc
    $l = [IntPtr]((([int]$y) -shl 16) -bor (([int]$x) -band 0xFFFF))
    [NgbMove.W]::PostMessage($h, 0x200, [IntPtr]0, $l) | Out-Null
    [NgbMove.W]::PostMessage($h, 0x201, [IntPtr]1, $l) | Out-Null
    [NgbMove.W]::PostMessage($h, 0x202, [IntPtr]0, $l) | Out-Null
    Start-Sleep -Milliseconds 700
}
# The confirmation's click areas: "Move into this folder" (kHitMigrateMove + 1, app.h) and its yes
function Ask-Hits($pkg, $old, [string[]]$extra) {
    & "$pkg\$launcher" @extra --module doa3 --migrate-ask "$old" --hits "$pkg\hits.txt" --snap "$pkg\ask.png" 1 | Out-Null
    $rows = foreach ($l in Get-Content "$pkg\hits.txt") { $v = $l.Split(' '); , @([int]$v[0], [double]$v[1], [double]$v[2], [double]$v[3], [double]$v[4]) }
    $move = ($rows | Where-Object { $_[0] -eq 3055 } | Select-Object -First 1)
    $yes = $rows[-1] # the panel's yes is the last area drawn (ui.cpp ask_panel)
    @{ move = $(if ($move) { $move[1..4] }); yes = $yes[1..4] }
}
# One move: the launcher opened on the confirmation, the choice and yes clicked, waited for the worker to end
function Run-Move($pkg, $old, $name) {
    $hits = Ask-Hits $pkg $old @()
    if (-not $hits.move) { throw "${name}: no move choice in the confirmation" }
    $p = Start-Process -FilePath "$pkg\$launcher" -ArgumentList @('--module', 'doa3', '--migrate-ask', "`"$old`"", '--page', '1') -WorkingDirectory $pkg -PassThru
    $h = [IntPtr]::Zero
    for ($i = 0; $i -lt 50 -and $h -eq [IntPtr]::Zero; $i++) { Start-Sleep -Milliseconds 100; $p.Refresh(); $h = $p.MainWindowHandle }
    Start-Sleep -Milliseconds 1500
    Click $h $hits.move
    Shot $h "$Out\$name-1-chosen.png"
    Click $h $hits.yes
    $t0 = Get-Date; $to = "$pkg\game_doa3"
    do { # over: pointed at the new folder and the old one gone; or nothing at the new folder after the start
        Start-Sleep -Seconds 2
        $done = ((Ini $pkg) -eq $to -and -not (Test-Path -LiteralPath "$old\game_doa3")) -or (((Get-Date) - $t0).TotalSeconds -gt 8 -and -not (Test-Path -LiteralPath "$to\default.xbe"))
    } until ($done -or ((Get-Date) - $t0).TotalMinutes -gt 10)
    Start-Sleep -Seconds 2
    Shot $h "$Out\$name-2-done.png"
    $p | Stop-Process -ErrorAction SilentlyContinue
    $p.WaitForExit(10000) | Out-Null
}
# The test's own folders out of the Recycle Bin (hard links: the game's files stay)
function Unrecycle($path) {
    $bin = (New-Object -ComObject Shell.Application).NameSpace(10)
    foreach ($it in @($bin.Items())) {
        $orig = $bin.GetDetailsOf($it, 1) + '\' + $it.Name
        if ($orig -ieq $path) { Remove-Item -Recurse -Force -LiteralPath $it.Path; $script:report += "taken out of the Recycle Bin: $path" }
    }
}

# --- same ---
$c = "$Out\same"; Remove-Item -Recurse -Force -LiteralPath $c -ErrorAction SilentlyContinue
New-Old "$c\old"; New-Pkg "$c\new"
Run-Move "$c\new" "$c\old" 'same'
Check 'same: pointed at the new folder' ((Ini "$c\new") -eq "$c\new\game_doa3")
Check 'same: the game is in the new folder' (Test-Path -LiteralPath "$c\new\game_doa3\default.xbe")
Check 'same: the old folder is gone' (-not (Test-Path -LiteralPath "$c\old\game_doa3"))
Remove-Item -Recurse -Force -LiteralPath $c

# --- notempty / nospace: the confirmation only ---
$c = "$Out\notempty"; Remove-Item -Recurse -Force -LiteralPath $c -ErrorAction SilentlyContinue
New-Old "$c\old"; New-Pkg "$c\new"
New-Item -ItemType Directory -Force "$c\new\game_doa3" | Out-Null; 'mine' | Set-Content "$c\new\game_doa3\note.txt"
$null = Ask-Hits "$c\new" "$c\old" @(); Copy-Item "$c\new\ask.png" "$Out\notempty-ask.png"
Check 'notempty: the old folder untouched' (Test-Path -LiteralPath "$c\old\game_doa3\default.xbe")
Remove-Item -Recurse -Force -LiteralPath $c

# --- cross, badcopy, nospace: another drive letter ---
$x = "$Out\xdrive"; New-Item -ItemType Directory -Force $x | Out-Null
if (Test-Path "${Drive}:\") { throw "${Drive}: is taken: give -Drive another letter" }
subst "${Drive}:" "$x"
try {
    $c = "$Out\cross"; Remove-Item -Recurse -Force -LiteralPath $c, "$x\new" -ErrorAction SilentlyContinue
    New-Old "$c\old"; New-Pkg "$x\new"
    $null = Ask-Hits "${Drive}:\new" "$c\old" @('--test-free', '1'); Copy-Item "$x\new\ask.png" "$Out\nospace-ask.png"
    Run-Move "${Drive}:\new" "$c\old" 'cross'
    Check 'cross: pointed at the new folder' ((Ini "${Drive}:\new") -eq "${Drive}:\new\game_doa3")
    Check 'cross: the copy is in the new folder' (Test-Path -LiteralPath "$x\new\game_doa3\default.xbe")
    Check 'cross: the old folder went to the Recycle Bin' (-not (Test-Path -LiteralPath "$c\old\game_doa3"))
    Unrecycle "$c\old\game_doa3"
    Remove-Item -Recurse -Force -LiteralPath $c, "$x\new"

    $c = "$Out\stop"; Remove-Item -Recurse -Force -LiteralPath $c -ErrorAction SilentlyContinue
    New-Old "$c\old"; New-Pkg "$x\new"
    $hits = Ask-Hits "${Drive}:\new" "$c\old" @()
    $p = Start-Process -FilePath "${Drive}:\new\$launcher" -ArgumentList @('--module', 'doa3', '--migrate-ask', "`"$c\old`"", '--page', '1') -WorkingDirectory "${Drive}:\new" -PassThru
    $h = [IntPtr]::Zero
    for ($i = 0; $i -lt 50 -and $h -eq [IntPtr]::Zero; $i++) { Start-Sleep -Milliseconds 100; $p.Refresh(); $h = $p.MainWindowHandle }
    Start-Sleep -Milliseconds 1500
    Click $h $hits.move
    Click $h $hits.yes
    $t0 = Get-Date; $part = 0
    do { # until part of the game is copied
        Start-Sleep -Milliseconds 300
        $part = (Get-ChildItem -LiteralPath "$x\new\game_doa3" -Recurse -File -ErrorAction SilentlyContinue | Measure-Object Length -Sum).Sum
    } until ($part -gt 300MB -or ((Get-Date) - $t0).TotalSeconds -gt 120)
    $script:report += "stop: closed with $([int]($part / 1MB)) MB of $([int]((Get-ChildItem -LiteralPath $Game -Recurse -File | Measure-Object Length -Sum).Sum / 1MB)) MB copied"
    [NgbMove.W]::PostMessage($h, 0x10, [IntPtr]0, [IntPtr]0) | Out-Null # WM_CLOSE
    Start-Sleep -Milliseconds 1000
    $p.Refresh(); Check 'stop: closing during the copy asks first' (-not $p.HasExited)
    Shot $h "$Out\stop-1-close-asked.png"
    Click $h @(656, 444, 836, 480) # ui.cpp ask_panel: its yes, 180 wide here ("Stop and close")
    $p.WaitForExit(30000) | Out-Null
    Check 'stop: Stop and close closes the launcher' $p.HasExited
    Check 'stop: the half-made copy is removed' (-not (Test-Path -LiteralPath "$x\new\game_doa3"))
    Check 'stop: launcher.ini points at the old folder' ((Ini "$x\new") -eq "$c\old\game_doa3")
    $n = (Get-ChildItem -LiteralPath "$c\old\game_doa3" -Recurse -File).Count
    Check "stop: the old folder whole ($n files)" ($n -eq (Get-ChildItem -LiteralPath $Game -Recurse -File).Count -and (Test-Path -LiteralPath "$c\old\game_doa3\default.xbe"))
    Remove-Item -Recurse -Force -LiteralPath $c, "$x\new"

    $c = "$Out\badcopy"; Remove-Item -Recurse -Force -LiteralPath $c -ErrorAction SilentlyContinue
    New-Old "$c\old" -Bad; New-Pkg "$x\new"
    $before = Ini "$x\new"
    Run-Move "${Drive}:\new" "$c\old" 'badcopy'
    Check 'badcopy: launcher.ini still points at the old folder' ((Ini "$x\new") -eq "$c\old\game_doa3")
    Check 'badcopy: the copy is removed' (-not (Test-Path -LiteralPath "$x\new\game_doa3\default.xbe"))
    Check 'badcopy: the old folder whole' (Test-Path -LiteralPath "$c\old\game_doa3\default.xbe")
    Remove-Item -Recurse -Force -LiteralPath $c, "$x\new"
} finally {
    subst "${Drive}:" /D
}
$report | Set-Content "$Out\report.txt" -Encoding utf8
$report
