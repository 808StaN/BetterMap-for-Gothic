Set-StrictMode -Version 3.0
$ErrorActionPreference = 'Stop'

$RepoRoot = Split-Path -Parent $PSScriptRoot
$Preset = 'g2a-x86'
$BuildRoot = Join-Path $RepoRoot "build\$Preset"
$PluginName = 'NB_UNION_PLUGIN_ALLOWED_03.dll'
$PluginPath = Join-Path $BuildRoot "Release\$PluginName"

function Invoke-Tool([string]$Name, [string[]]$Arguments) {
    $app = Get-Command $Name -CommandType Application | Select-Object -First 1
    & $app.Source @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$Name $($Arguments -join ' ') failed (exit $LASTEXITCODE)."
    }
}

function Get-RegistryValue([string]$Key, [string]$Name) {
    $item = Get-Item -LiteralPath $Key -ErrorAction SilentlyContinue
    if ($item) { $item.GetValue($Name) }
}

function Get-SteamLibraries {
    $steamRoots = @(
        Get-RegistryValue 'HKCU:\Software\Valve\Steam' 'SteamPath'
        Get-RegistryValue 'HKLM:\Software\Valve\Steam' 'InstallPath'
        Get-RegistryValue 'HKLM:\Software\WOW6432Node\Valve\Steam' 'InstallPath'
        if (${env:ProgramFiles(x86)}) { Join-Path ${env:ProgramFiles(x86)} 'Steam' }
    ) | Sort-Object -Unique

    $libraries = foreach ($steam in $steamRoots) {
        $steam
        $vdf = Join-Path $steam 'steamapps\libraryfolders.vdf'
        if (Test-Path -LiteralPath $vdf -PathType Leaf) {
            # Modern VDFs use path keys; old ones use numbered keys.
            foreach ($match in [regex]::Matches([string](Get-Content -LiteralPath $vdf -Raw), '(?mi)^\s*"(?:path|\d+)"\s*"((?:\\.|[^"\\])*)"')) {
                $library = $match.Groups[1].Value -replace '\\([\\"])', '$1'
                if ([IO.Path]::IsPathRooted($library)) { $library }
            }
        }
    }
    $libraries | Where-Object { $_ } | Sort-Object -Unique
}

function Get-GameCandidates {
    foreach ($library in Get-SteamLibraries) {
        Get-ChildItem -LiteralPath (Join-Path $library 'steamapps\common') -Directory -ErrorAction SilentlyContinue |
            Where-Object Name -Match '^Gothic II(?: [\u2013\u2014-] kopia)?$' |
            ForEach-Object FullName
    }

    foreach ($key in @('HKLM:\Software\GOG.com\Games', 'HKLM:\Software\WOW6432Node\GOG.com\Games')) {
        foreach ($game in (Get-ChildItem -LiteralPath $key -ErrorAction SilentlyContinue)) {
            if ($game.GetValue('gameName') -match '^Gothic (?:II|2)(?:[: -]+(?:Gold(?: Edition)?|Night of the Raven))?$') {
                $game.GetValue('path')
            }
        }
    }
}

function Test-UnionGame([string]$Root) {
    (Test-Path -LiteralPath (Join-Path $Root 'System\Gothic2.exe') -PathType Leaf) -and
        (Test-Path -LiteralPath (Join-Path $Root 'Data\Union.vdf') -PathType Leaf)
}

function Resolve-GameRoot([string]$GamePath) {
    if (-not $GamePath) { $GamePath = $env:GOTHIC2_GAME_PATH }
    if ($GamePath) {
        $root = Get-Item -LiteralPath $GamePath
        if ($root -isnot [IO.DirectoryInfo] -or -not (Test-UnionGame $root.FullName)) {
            throw "Not a Union-ready Gothic II directory: '$GamePath' (expected System\Gothic2.exe and Data\Union.vdf)."
        }
        return $root.FullName
    }

    $roots = @(Get-GameCandidates | Where-Object { $_ -and (Test-UnionGame $_) } |
        ForEach-Object { (Get-Item -LiteralPath $_).FullName } | Sort-Object -Unique)
    if ($roots.Count -eq 1) { return $roots[0] }
    if ($roots.Count -gt 1) {
        throw "Multiple Union-ready Gothic II installs found. Use -GamePath to choose:`n$($roots -join "`n")"
    }
    throw 'No Union-ready Gothic II install found (expected System\Gothic2.exe and Data\Union.vdf). Use -GamePath or set GOTHIC2_GAME_PATH.'
}

function Publish-StagedFile([string]$Destination, [bool]$Replace, [scriptblock]$Write, [scriptblock]$BeforePublish = {}) {
    $temp = Join-Path (Split-Path -Parent $Destination) ('.gothicminimap-' + [guid]::NewGuid().ToString('N') + '.tmp')
    $stream = [IO.File]::Open($temp, 'CreateNew', 'ReadWrite', 'None')
    try {
        try { & $Write $stream } finally { $stream.Dispose() }
        & $BeforePublish
        if ($Replace) {
            [IO.File]::Replace($temp, $Destination, [NullString]::Value)
        } else {
            [IO.File]::Move($temp, $Destination)
        }
    } finally {
        [IO.File]::Delete($temp)
    }
}
