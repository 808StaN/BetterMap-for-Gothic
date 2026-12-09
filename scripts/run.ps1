[CmdletBinding(SupportsShouldProcess)]
param(
    [ValidateNotNullOrEmpty()][string]$GamePath,
    [Alias('GameArgs')][string]$GameArguments
)

. "$PSScriptRoot\common.ps1"

$system = Join-Path (Resolve-GameRoot $GamePath) 'System'
$launch = @{
    FilePath = Join-Path $system 'Gothic2.exe'
    WorkingDirectory = $system
}
if ($GameArguments) { $launch.ArgumentList = $GameArguments }
if ($PSCmdlet.ShouldProcess($launch.FilePath, 'Launch Gothic II')) {
    Start-Process @launch
}
Write-Host "Plugin log: $(Join-Path $system 'BetterMapStandalone.log')"
Write-Host "Proof images: $(Join-Path $system 'GothicMinimap')"
