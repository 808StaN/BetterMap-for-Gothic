[CmdletBinding()]
param([ValidateSet('G1', 'G2A', 'MP')][string]$Game = 'G2A')

. "$PSScriptRoot\common.ps1"

if ($Game -ne 'G2A') {
    $Preset = $Game.ToLowerInvariant() + '-x86'
    $PluginPath = Join-Path $RepoRoot "build\$Preset\union-hud\Release\$PluginName"
}

Push-Location -LiteralPath $RepoRoot
try {
    Invoke-Tool cmake @('--preset', $Preset)
    Invoke-Tool cmake @('--build', '--preset', $Preset)
    Invoke-Tool ctest @('--preset', $Preset)
    if (-not (Test-Path -LiteralPath $PluginPath -PathType Leaf)) { throw "Build did not produce '$PluginPath'." }
    Write-Host "Built and tested: $PluginPath"
} finally {
    Pop-Location
}
