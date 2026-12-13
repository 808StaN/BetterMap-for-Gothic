[CmdletBinding()]
param([string]$VdfsTool = $env:GOTHIC_VDFS_TOOL)

. "$PSScriptRoot\common.ps1"

if (-not $VdfsTool) {
    $tool = Get-Command GothicVDFS.exe -CommandType Application -ErrorAction SilentlyContinue |
        Select-Object -First 1
    if ($tool) { $VdfsTool = $tool.Source }
}
if (-not $VdfsTool) {
    foreach ($library in Get-SteamLibraries) {
        $candidate = Join-Path $library 'steamapps\common\Gothic II\_work\tools\VDFS\GothicVDFS.exe'
        if (Test-Path -LiteralPath $candidate -PathType Leaf) {
            $VdfsTool = $candidate
            break
        }
    }
    if (-not $VdfsTool) { throw 'Pass -VdfsTool <path to GothicVDFS.exe> or set GOTHIC_VDFS_TOOL.' }
}
$VdfsTool = (Get-Item -LiteralPath $VdfsTool).FullName
& "$PSScriptRoot\build.ps1" -Game MP

$build = Join-Path $RepoRoot 'build\mp-x86'
$dll = Get-Item -LiteralPath (Join-Path $build "union-hud\Release\$PluginName")
$version = (Get-Content -LiteralPath (Join-Path $build 'CMakeCache.txt') |
    Select-String '^CMAKE_PROJECT_VERSION:STATIC=(.+)$').Matches[0].Groups[1].Value
if ($dll.VersionInfo.ProductVersion -ne $version) {
    throw "Expected BetterMap $version, found '$($dll.VersionInfo.ProductVersion)'."
}

& "$PSScriptRoot\package-vdf.ps1" -UnionHud -VdfsTool $VdfsTool
$archive = Join-Path $RepoRoot 'dist\BetterMap.vdf'
$plugins = [IO.Directory]::CreateDirectory((Join-Path $RepoRoot 'workshop\content\Data\Plugins'))
$target = Join-Path $plugins.FullName 'BetterMap.vdf'
Publish-StagedFile $target ([IO.File]::Exists($target)) {
    param($output)
    $inputVolume = [IO.File]::OpenRead($archive)
    try { $inputVolume.CopyTo($output) } finally { $inputVolume.Dispose() }
}
Write-Host "Staged BetterMap $version at $target"
foreach ($game in 'g1','g2') {
    & "$PSScriptRoot\workshop.ps1" -Game $game -Action publish
}
