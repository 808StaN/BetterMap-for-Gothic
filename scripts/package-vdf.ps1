[CmdletBinding(DefaultParameterSetName='Regular')]
param(
    [Parameter(Mandatory)][string]$VdfsTool,
    [Parameter(ParameterSetName='Diagnostic')][switch]$Diagnostic,
    [Parameter(ParameterSetName='UnionLoop')][switch]$UnionLoop,
    [Parameter(ParameterSetName='UnionBsp')][switch]$UnionBsp,
    [Parameter(ParameterSetName='UnionBmp')][switch]$UnionBmp,
    [Parameter(ParameterSetName='UnionPair')][switch]$UnionPair,
    [Parameter(ParameterSetName='UnionHud')][switch]$UnionHud
)

. "$PSScriptRoot\common.ps1"

$tool = (Get-Item -LiteralPath $VdfsTool).FullName
$volumeName = 'GothicMinimap.vdf'
if ($Diagnostic) {
    $PluginPath = Join-Path $BuildRoot "diagnostic\Release\$PluginName"
    $volumeName = 'GothicMinimap-Diagnostic.vdf'
} elseif ($UnionLoop) {
    $PluginPath = Join-Path $BuildRoot "union-loop\Release\$PluginName"
    $volumeName = 'GothicMinimap-UnionLoop.vdf'
} elseif ($UnionBsp) {
    $PluginPath = Join-Path $BuildRoot "union-bsp\Release\$PluginName"
    $volumeName = 'GothicMinimap-UnionBsp.vdf'
} elseif ($UnionBmp) {
    $PluginPath = Join-Path $BuildRoot "union-bmp\Release\$PluginName"
    $volumeName = 'GothicMinimap-UnionBmp.vdf'
} elseif ($UnionPair) {
    $PluginPath = Join-Path $BuildRoot "union-pair\Release\$PluginName"
    $volumeName = 'GothicMinimap-UnionPair.vdf'
} elseif ($UnionHud) {
    $PluginPath = Join-Path $BuildRoot "union-hud\Release\$PluginName"
    $volumeName = 'GothicMinimap-UnionHud.vdf'
}
if (-not (Test-Path -LiteralPath $PluginPath -PathType Leaf)) {
    throw "Missing '$PluginPath'. Run build.ps1 first."
}

$stage = Join-Path $BuildRoot ('vdf-' + [guid]::NewGuid().ToString('N'))
try {
    $autorun = [IO.Directory]::CreateDirectory((Join-Path $stage 'System\Autorun'))
    [IO.File]::Copy($PluginPath, (Join-Path $autorun.FullName $PluginName))
    if ($UnionHud) {
        [IO.File]::Copy((Join-Path $PSScriptRoot 'GothicMinimapMenu.d'),
            (Join-Path $autorun.FullName 'GothicMinimapMenu.d'))
    }
    [IO.File]::Copy((Join-Path $PSScriptRoot 'GothicMinimap.vm'), (Join-Path $stage 'GothicMinimap.vm'))
    $process = Start-Process -FilePath $tool -ArgumentList '/B GothicMinimap.vm' -WorkingDirectory $stage -Wait -PassThru
    $volume = Join-Path $stage 'GothicMinimap.vdf'
    if ($process.ExitCode -ne 0 -or -not (Test-Path -LiteralPath $volume -PathType Leaf)) {
        throw "GothicVDFS did not build the archive (exit $($process.ExitCode))."
    }

    $dist = Join-Path $RepoRoot 'dist'
    [void][IO.Directory]::CreateDirectory($dist)
    $target = Join-Path $dist $volumeName
    Publish-StagedFile $target (Test-Path -LiteralPath $target -PathType Leaf) {
        param($output)
        $inputVolume = [IO.File]::OpenRead($volume)
        try { $inputVolume.CopyTo($output) } finally { $inputVolume.Dispose() }
    }
    Write-Host "Packaged: $target"
} finally {
    if (Test-Path -LiteralPath $stage -PathType Container) {
        Remove-Item -LiteralPath $stage -Recurse
    }
}
