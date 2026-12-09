[CmdletBinding()]
param()

. "$PSScriptRoot\common.ps1"

$notices = Join-Path $RepoRoot 'THIRD_PARTY_NOTICES.md'
if (-not (Test-Path -LiteralPath $notices -PathType Leaf)) {
    $textNotices = Join-Path $RepoRoot 'THIRD_PARTY_NOTICES.txt'
    if (Test-Path -LiteralPath $textNotices -PathType Leaf) { $notices = $textNotices }
}
$files = [ordered]@{
    "System/Autorun/$PluginName" = $PluginPath
    'README.md' = Join-Path $RepoRoot 'README.md'
    'docs/plan.md' = Join-Path $RepoRoot 'docs\plan.md'
    'docs/research.md' = Join-Path $RepoRoot 'docs\research.md'
    'docs/verification.md' = Join-Path $RepoRoot 'docs\verification.md'
    ([IO.Path]::GetFileName($notices)) = $notices
    'licenses/union_api-LICENSE' = Join-Path $BuildRoot '_deps\union_api-src\LICENSE'
    'licenses/gothic_api-LICENSE' = Join-Path $BuildRoot '_deps\gothic_api-src\LICENSE'
    'licenses/detours-LICENSE.md' = Join-Path $BuildRoot '_deps\union_api-src\dependencies\detours\LICENSE.md'
}
foreach ($file in $files.Values) {
    if (-not (Test-Path -LiteralPath $file -PathType Leaf)) { throw "Missing package input '$file'." }
}

Add-Type -AssemblyName System.IO.Compression, System.IO.Compression.FileSystem
$dist = Join-Path $RepoRoot 'dist'
$zip = Join-Path $dist "BetterMap-Standalone-$Preset.zip"
[void][IO.Directory]::CreateDirectory($dist)
Publish-StagedFile $zip (Test-Path -LiteralPath $zip -PathType Leaf) {
    param($output)
    $archive = [IO.Compression.ZipArchive]::new($output, 'Create', $true)
    try {
        foreach ($file in $files.GetEnumerator()) {
            [void][IO.Compression.ZipFileExtensions]::CreateEntryFromFile($archive, $file.Value, $file.Key)
        }
    } finally {
        $archive.Dispose()
    }
}
Write-Host "Packaged: $zip"
