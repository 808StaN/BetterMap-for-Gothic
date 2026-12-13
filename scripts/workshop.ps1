[CmdletBinding()]
param(
    [Parameter(Mandatory)][ValidateSet('g1','g2')][string]$Game,
    [Parameter(Mandatory)][ValidateSet('publish','update')][string]$Action,
    [string]$ModId,
    [string]$ChangeNote,
    [switch]$Upload
)

. "$PSScriptRoot\common.ps1"

$folder = if ($Game -eq 'g1') { 'Gothic' } else { 'Gothic II' }
$uploader = foreach ($library in Get-SteamLibraries) {
    $exe = Join-Path $library "steamapps\common\$folder\launcher\GothicSteamWorkshopUploader.exe"
    if (Test-Path -LiteralPath $exe -PathType Leaf) {
        (Get-Item -LiteralPath $exe).FullName
        break
    }
}
if (-not $uploader) { throw "Cannot find the Steam Workshop uploader for $folder. Check the Workshop branch in Steam." }

$workshop = Join-Path $RepoRoot 'workshop'
$content = Join-Path $workshop 'content'
$preview = Join-Path $workshop 'graphics\preview.png'
$vdf = Join-Path $content 'Data\Plugins\BetterMap.vdf'
$files = @(Get-ChildItem -LiteralPath $content -Force -Recurse -File)
if ($files.Count -ne 1 -or $files[0].FullName -ne $vdf -or $files[0].Length -eq 0) {
    throw 'Workshop content must contain only Data\Plugins\BetterMap.vdf. Run prepare-release.ps1.'
}
if ((Get-FileHash -LiteralPath $vdf).Hash -ne (Get-FileHash -LiteralPath (Join-Path $RepoRoot 'dist\BetterMap.vdf')).Hash) {
    throw 'Staged VDF differs from dist. Run prepare-release.ps1 again.'
}
if (-not (Test-Path -LiteralPath $preview -PathType Leaf)) { throw "Missing $preview" }

$arguments = @($Action, "--game=$Game", "--content=$content", "--preview=$preview")
if ($Action -eq 'publish') {
    if ($ModId -or $ChangeNote) { throw 'Use update for an existing Workshop item.' }
    $arguments += '--title=BetterMap - World Map and Minimap', '--tags=Addon,Utility,Plugin,Union'
    $arguments += "--description=World map and minimap for $folder. Requires Union."
} else {
    if ($ModId -notmatch '^[1-9][0-9]*$') { throw 'Specify -ModId with the Workshop item ID for this game.' }
    $arguments += "--mod=$ModId"
    if ($ChangeNote) { $arguments += "--changenote=$ChangeNote" }
}

if (-not $Upload) {
    Write-Host "Dry run: $uploader"
    Write-Host ($arguments -join "`n")
    return
}
Push-Location -LiteralPath (Split-Path -Parent $uploader)
try {
    & $uploader @arguments
    if ($LASTEXITCODE -ne 0) { throw "Workshop uploader exited with code $LASTEXITCODE." }
} finally {
    Pop-Location
}
