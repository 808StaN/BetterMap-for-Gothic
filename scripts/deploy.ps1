[CmdletBinding(SupportsShouldProcess)]
param([ValidateNotNullOrEmpty()][string]$GamePath)

. "$PSScriptRoot\common.ps1"

function Assert-GameStopped {
    if (Get-Process | Where-Object ProcessName -Match '^Gothic(?:2|Starter)') {
        throw 'Close all Gothic II and Gothic Starter processes before deploying.'
    }
}

function Assert-PlainPath([string]$Path) {
    for ($part = $Path; $part; $part = [IO.Path]::GetDirectoryName($part)) {
        try { $attributes = [IO.File]::GetAttributes($part) }
        catch [IO.FileNotFoundException], [IO.DirectoryNotFoundException] { continue }
        if ($attributes -band [IO.FileAttributes]::ReparsePoint) {
            throw "Refusing to deploy through a link or reparse point: '$part'. Use its physical path."
        }
    }
}

function Assert-PluginOwnership([string]$Path, [string]$OwnedHash) {
    if (Test-Path -LiteralPath $Path) {
        if (-not $OwnedHash -or -not (Test-Path -LiteralPath $Path -PathType Leaf) -or
            (Get-FileHash -LiteralPath $Path).Hash -ne $OwnedHash) {
            throw "Refusing to overwrite '$Path': no matching deployment receipt. Check the existing file and move it aside manually only if appropriate."
        }
    } elseif ($OwnedHash) {
        throw "Deployment target '$Path' changed while preparing the update. Try again."
    }
}

function Assert-NoOtherMapPlugin {
    foreach ($directory in @($autorun, (Join-Path $root 'Data'), (Join-Path $root 'Data\Plugins'))) {
        Assert-PlainPath $directory
        if (-not (Test-Path -LiteralPath $directory -PathType Container)) { continue }
        foreach ($item in (Get-ChildItem -LiteralPath $directory -Force)) {
            if ($item.FullName -ne $target -and $item.Name -match '^(GothicMinimap|BetterMap)(?:-.*)?\.(vdf|dll)$') {
                throw "Refusing to deploy alongside '$($item.FullName)'. Move the previous plugin out of the game directory first."
            }
        }
    }
}

$root = Resolve-GameRoot $GamePath
$autorun = Join-Path $root 'System\Autorun'
$target = Join-Path $autorun $PluginName
Assert-GameStopped
Assert-PlainPath $target
Assert-NoOtherMapPlugin
if (-not (Test-Path -LiteralPath $PluginPath -PathType Leaf)) { throw "Missing '$PluginPath'. Run build.ps1 first." }

$sha = [Security.Cryptography.SHA256]::Create()
try {
    $key = [BitConverter]::ToString($sha.ComputeHash([Text.Encoding]::UTF8.GetBytes($target.ToUpperInvariant()))).Replace('-', '')
} finally {
    $sha.Dispose()
}
$receiptDir = Join-Path ([Environment]::GetFolderPath('LocalApplicationData')) 'BetterMap\Deployments'
$receipt = Join-Path $receiptDir "$key.sha256"
Assert-PlainPath $receipt
$hasReceipt = Test-Path -LiteralPath $receipt
$recordedHash = if ($hasReceipt) { [IO.File]::ReadAllText($receipt).Trim() }
if ($hasReceipt -and $recordedHash -notmatch '\A[0-9a-f]{64}\z') { throw "Invalid deployment receipt '$receipt'." }

$hasPlugin = Test-Path -LiteralPath $target
$ownedHash = if ($hasPlugin) { $recordedHash }
Assert-PluginOwnership $target $ownedHash
if ($ownedHash -and (Get-FileHash -LiteralPath $PluginPath).Hash -eq $ownedHash) {
    Write-Host "Already deployed: $target"
    return
}
if (-not $PSCmdlet.ShouldProcess($target, "Deploy $PluginName")) { return }

Assert-GameStopped
Assert-PlainPath $target
Assert-PlainPath $receipt
[void][IO.Directory]::CreateDirectory($receiptDir)
[void][IO.Directory]::CreateDirectory($autorun)
$newHash = Publish-StagedFile $target $hasPlugin {
    param($output)
    $inputFile = [IO.File]::OpenRead($PluginPath)
    try { $inputFile.CopyTo($output) } finally { $inputFile.Dispose() }
    $output.Position = 0
    (Get-FileHash -InputStream $output).Hash
} {
    Assert-PlainPath $target
    Assert-PluginOwnership $target $ownedHash
    Assert-GameStopped
    Assert-NoOtherMapPlugin
}
try {
    Assert-PlainPath $receipt
    Publish-StagedFile $receipt $hasReceipt {
        param($output)
        $bytes = [Text.Encoding]::ASCII.GetBytes("$newHash`n")
        $output.Write($bytes, 0, $bytes.Length)
    } {
        Assert-PlainPath $receipt
        if ($hasReceipt -and [IO.File]::ReadAllText($receipt).Trim() -ne $recordedHash) {
            throw 'The ownership receipt changed during deployment.'
        }
    }
} catch {
    throw "Deployed '$target', but could not update its ownership receipt. Future updates will refuse to overwrite it: $_"
}
Write-Host "Deployed: $target"
