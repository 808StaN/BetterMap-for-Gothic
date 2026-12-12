[CmdletBinding(DefaultParameterSetName='Regular')]
param(
    [Parameter(Mandatory)][string]$VdfsTool,
    [Parameter(ParameterSetName='Diagnostic')][switch]$Diagnostic,
    [Parameter(ParameterSetName='UnionLoop')][switch]$UnionLoop,
    [Parameter(ParameterSetName='UnionBsp')][switch]$UnionBsp,
    [Parameter(ParameterSetName='UnionBmp')][switch]$UnionBmp,
    [Parameter(ParameterSetName='UnionPair')][switch]$UnionPair,
    [Parameter(ParameterSetName='UnionHud')][switch]$UnionHud,
    [Parameter(ParameterSetName='G2AHud')][switch]$G2AHud,
    [Parameter(ParameterSetName='G1Diagnostic')][switch]$G1Diagnostic,
    [Parameter(ParameterSetName='G1Hud')][switch]$G1Hud
)

. "$PSScriptRoot\common.ps1"

$tool = (Get-Item -LiteralPath $VdfsTool).FullName
$volumeName = 'BetterMap-Standalone.vdf'
if ($G1Diagnostic -or $G1Hud) {
    $BuildRoot = Join-Path $RepoRoot 'build\g1-x86'
    if ($G1Hud) {
        $PluginPath = Join-Path $BuildRoot "union-hud\Release\$PluginName"
        $volumeName = 'BetterMap-G1.vdf'
    } else {
        $PluginPath = Join-Path $BuildRoot "union-bsp\Release\$PluginName"
        $volumeName = 'BetterMap-G1-Diagnostic.vdf'
    }
} elseif ($Diagnostic) {
    $PluginPath = Join-Path $BuildRoot "diagnostic\Release\$PluginName"
    $volumeName = 'BetterMap-Diagnostic.vdf'
} elseif ($UnionLoop) {
    $PluginPath = Join-Path $BuildRoot "union-loop\Release\$PluginName"
    $volumeName = 'BetterMap-UnionLoop.vdf'
} elseif ($UnionBsp) {
    $PluginPath = Join-Path $BuildRoot "union-bsp\Release\$PluginName"
    $volumeName = 'BetterMap-UnionBsp.vdf'
} elseif ($UnionBmp) {
    $PluginPath = Join-Path $BuildRoot "union-bmp\Release\$PluginName"
    $volumeName = 'BetterMap-UnionBmp.vdf'
} elseif ($UnionPair) {
    $PluginPath = Join-Path $BuildRoot "union-pair\Release\$PluginName"
    $volumeName = 'BetterMap-UnionPair.vdf'
} elseif ($G2AHud) {
    $PluginPath = Join-Path $BuildRoot "union-hud\Release\$PluginName"
    $volumeName = 'BetterMap-G2A.vdf'
} elseif ($UnionHud) {
    $BuildRoot = Join-Path $RepoRoot 'build\mp-x86'
    $PluginPath = Join-Path $BuildRoot "union-hud\Release\$PluginName"
    $volumeName = 'BetterMap.vdf'
}
if (-not (Test-Path -LiteralPath $PluginPath -PathType Leaf)) {
    $build = if ($UnionHud) { 'build.ps1 -Game MP' }
        elseif ($G1Diagnostic -or $G1Hud) { 'build.ps1 -Game G1' }
        else { 'build.ps1' }
    throw "Missing '$PluginPath'. Run $build first."
}

$stage = Join-Path $BuildRoot ('vdf-' + [guid]::NewGuid().ToString('N'))
try {
    $autorun = [IO.Directory]::CreateDirectory((Join-Path $stage 'System\Autorun'))
    [IO.File]::Copy($PluginPath, (Join-Path $autorun.FullName $PluginName))
    if ($UnionHud -or $G1Hud -or $G2AHud) {
        [IO.File]::Copy((Join-Path $PSScriptRoot 'BetterMapMenu.d'),
            (Join-Path $autorun.FullName 'BetterMapMenu.d'))
    }
    [IO.File]::Copy((Join-Path $PSScriptRoot 'BetterMap.vm'), (Join-Path $stage 'BetterMap.vm'))
    $process = Start-Process -FilePath $tool -ArgumentList '/B BetterMap.vm' -WorkingDirectory $stage -Wait -PassThru
    $volume = Join-Path $stage 'BetterMap.vdf'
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
