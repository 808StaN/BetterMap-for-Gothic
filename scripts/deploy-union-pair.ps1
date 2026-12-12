[CmdletBinding(SupportsShouldProcess)]
param(
    [Parameter(Mandatory)][ValidateNotNullOrEmpty()][string]$GamePath,
    [Parameter(Mandatory)][ValidateNotNullOrEmpty()][string]$VdfsTool,
    [switch]$Plugins,
    [switch]$UnionHud,
    [ValidateSet('GothicMinimap.vdf', 'GothicMinimap-Diagnostic.vdf', 'GothicMinimap-UnionLoop.vdf',
        'GothicMinimap-UnionBsp.vdf', 'GothicMinimap-UnionBmp.vdf', 'GothicMinimap-UnionPair.vdf', 'GothicMinimap-UnionHud.vdf',
        'BetterMap.vdf', 'BetterMap-Standalone.vdf', 'BetterMap-Diagnostic.vdf', 'BetterMap-UnionLoop.vdf',
        'BetterMap-UnionBsp.vdf', 'BetterMap-UnionBmp.vdf', 'BetterMap-UnionPair.vdf')]
    [string]$PreviousVdf,
    [ValidatePattern('\A[0-9a-fA-F]{64}\z')][string]$PreviousSha256
)

. "$PSScriptRoot\common.ps1"

function Assert-PlainPath([string]$Path) {
    for ($part = $Path; $part; $part = [IO.Path]::GetDirectoryName($part)) {
        try { $attributes = [IO.File]::GetAttributes($part) }
        catch [IO.FileNotFoundException], [IO.DirectoryNotFoundException] { continue }
        if ($attributes -band [IO.FileAttributes]::ReparsePoint) {
            throw "Refusing to use a link or reparse point: '$part'. Use its physical path."
        }
    }
}

function Get-VerifiedPrevious {
    $previous = $null
    foreach ($directory in @($data, $pluginsDir, $autorun)) {
        Assert-PlainPath $directory
        if (-not (Test-Path -LiteralPath $directory)) { continue }
        if (-not (Test-Path -LiteralPath $directory -PathType Container)) {
            throw "Expected a directory: '$directory'."
        }
        foreach ($item in (Get-ChildItem -LiteralPath $directory -Force)) {
            if ($item.Name -notmatch '(minimap.*|^BetterMap(?:-.*)?)\.(vdf|dll)$') { continue }
            if ($directory -eq $autorun -or $item.Name -ne $PreviousVdf -or $previous -or $item.PSIsContainer) {
                throw "Refusing to deploy alongside '$($item.FullName)'."
            }
            Assert-PlainPath $item.FullName
            if ((Get-FileHash -LiteralPath $item.FullName -Algorithm SHA256).Hash -ne $PreviousSha256) {
                throw "SHA256 does not match '$($item.FullName)'."
            }
            $previous = $item.FullName
        }
    }
    if ($PreviousVdf -and -not $previous) { throw "Previous VDF '$PreviousVdf' not found in Data or Data\Plugins." }
    $previous
}

function Assert-GameStopped {
    if (Get-Process | Where-Object ProcessName -Match '^Gothic(?:2|Starter)') {
        throw 'Close all Gothic II and Gothic Starter processes before deploying.'
    }
}

function Copy-ToStream([string]$Path, [IO.Stream]$OutputStream) {
    $sourceStream = [IO.File]::OpenRead($Path)
    try { $sourceStream.CopyTo($OutputStream) } finally { $sourceStream.Dispose() }
}

if ([bool]$PreviousVdf -ne [bool]$PreviousSha256) {
    throw 'Supply -PreviousVdf and -PreviousSha256 together.'
}
$root = Resolve-GameRoot $GamePath
$data = Join-Path $root 'Data'
$pluginsDir = Join-Path $data 'Plugins'
$autorun = Join-Path $root 'System\Autorun'
$destination = if ($Plugins) { $pluginsDir } else { $data }
$variant = if ($UnionHud) { 'UnionHud' } else { 'UnionPair' }
if ($UnionHud) { $BuildRoot = Join-Path $RepoRoot 'build\mp-x86' }
$name = if ($UnionHud) { 'BetterMap.vdf' } else { 'BetterMap-UnionPair.vdf' }
$target = Join-Path $destination $name
$artifact = Join-Path $RepoRoot "dist\$name"
$gamePrefix = $root.TrimEnd('\') + '\'
foreach ($path in @($BuildRoot, $artifact)) {
    if ($path -eq $root -or $path.StartsWith($gamePrefix, [StringComparison]::OrdinalIgnoreCase)) {
        throw "Build and package output must be outside the game directory: '$path'."
    }
    Assert-PlainPath $path
}

$previous = Get-VerifiedPrevious
Assert-GameStopped
if (-not $PSCmdlet.ShouldProcess($target, "Build and test, package, and deploy $variant")) { return }

$package = Join-Path $PSScriptRoot 'package-vdf.ps1'
if (-not (Get-Command -Name $package).Parameters.ContainsKey($variant)) {
    throw "This checkout of package-vdf.ps1 does not support -$variant."
}
$tool = Get-Item -LiteralPath $VdfsTool
if ($tool -isnot [IO.FileInfo]) { throw "Expected a VDFS tool file: '$VdfsTool'." }
$game = if ($UnionHud) { 'MP' } else { 'G2A' }
& "$PSScriptRoot\build.ps1" -Game $game
$packageArgs = @{ VdfsTool = $tool.FullName }
$packageArgs[$variant] = $true
& $package @packageArgs

Assert-PlainPath $artifact
Assert-PlainPath $BuildRoot
$work = Join-Path $BuildRoot ('deploy-union-pair-' + [guid]::NewGuid().ToString('N'))
[void][IO.Directory]::CreateDirectory($work)
$staged = Join-Path $work 'staged.vdf'
$backupPath = if ($previous) { Join-Path $work $PreviousVdf }
$backup = $null
try {
    [IO.File]::Copy($artifact, $staged)
    Assert-GameStopped
    if ((Get-VerifiedPrevious) -ne $previous) { throw 'The previous VDF changed locations during deployment.' }
    if ($previous) {
        [IO.File]::Copy($previous, $backupPath)
        if ((Get-FileHash -LiteralPath $backupPath -Algorithm SHA256).Hash -ne $PreviousSha256) {
            throw 'The previous VDF changed while making its backup.'
        }
        $backup = $backupPath
        Write-Host "Backup: $backup"
    }

    Assert-PlainPath $destination
    [void][IO.Directory]::CreateDirectory($destination)
    $removed = [ref]$false
    try {
        # Publish from a same-directory temp file without overwriting an existing VDF.
        Publish-StagedFile $target $false { param($output) Copy-ToStream $staged $output } {
            if ((Get-VerifiedPrevious) -ne $previous) { throw 'The previous VDF changed locations during deployment.' }
            Assert-GameStopped
            if ($previous) {
                [IO.File]::Delete($previous)
                $removed.Value = $true
            }
        }
    } catch {
        if ($removed.Value) {
            try {
                Assert-PlainPath $previous
                Publish-StagedFile $previous $false { param($output) Copy-ToStream $backup $output }
            } catch {
                throw "Deploy and rollback failed. Restore '$backup' to '$previous' manually: $_"
            }
        }
        throw
    }
} finally {
    [IO.File]::Delete($staged)
    if (-not $backup) {
        if ($backupPath) { [IO.File]::Delete($backupPath) }
        [IO.Directory]::Delete($work)
    }
}
Write-Host "Deployed: $target"
