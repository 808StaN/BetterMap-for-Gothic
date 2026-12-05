[CmdletBinding()]
param()

. "$PSScriptRoot\common.ps1"

Invoke-Tool git @('--version')
Invoke-Tool cmake @('--version')

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
$vs = if (Test-Path -LiteralPath $vswhere -PathType Leaf) {
    Invoke-Tool $vswhere @('-latest', '-products', '*', '-version', '[17.0,18.0)', '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-property', 'installationPath')
}
if (-not $vs -or -not (Get-ChildItem -Path (Join-Path $vs 'VC\Tools\MSVC\*\bin\Host*\x86\cl.exe') -File -ErrorAction SilentlyContinue)) {
    throw 'Install Visual Studio 2022 or Build Tools 2022 with the MSVC x64/x86 build tools.'
}

$kitRoots = @(
    Get-RegistryValue 'HKLM:\SOFTWARE\Microsoft\Windows Kits\Installed Roots' 'KitsRoot10'
    Get-RegistryValue 'HKLM:\SOFTWARE\WOW6432Node\Microsoft\Windows Kits\Installed Roots' 'KitsRoot10'
    Join-Path ${env:ProgramFiles(x86)} 'Windows Kits\10'
) | Sort-Object -Unique
$sdk = foreach ($kit in $kitRoots) {
    foreach ($include in (Get-ChildItem -LiteralPath (Join-Path $kit 'Include') -Directory -ErrorAction SilentlyContinue)) {
        $version = $include.Name
        if ((Test-Path -LiteralPath (Join-Path $include.FullName 'um\Windows.h') -PathType Leaf) -and
            (Test-Path -LiteralPath (Join-Path $include.FullName 'ucrt\stdio.h') -PathType Leaf) -and
            (Test-Path -LiteralPath (Join-Path $kit "Lib\$version\um\x86\kernel32.lib") -PathType Leaf) -and
            (Test-Path -LiteralPath (Join-Path $kit "Lib\$version\ucrt\x86\ucrt.lib") -PathType Leaf)) {
            $version
        }
    }
}
if (-not $sdk) { throw 'Install a Windows 10 or 11 SDK with x86 libraries (via the Visual Studio Installer).' }

Push-Location -LiteralPath $RepoRoot
try { Invoke-Tool cmake @('--preset', $Preset) } finally { Pop-Location }
