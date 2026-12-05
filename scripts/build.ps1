[CmdletBinding()]
param()

. "$PSScriptRoot\common.ps1"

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
