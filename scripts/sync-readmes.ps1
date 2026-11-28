param([switch]$Check)
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$modDirs = @(Get-ChildItem (Join-Path $root 'mods') -Directory | Sort-Object Name)
if (-not $modDirs.Count) { throw 'No mod directories found under mods/.' }
$sources = foreach ($dir in $modDirs) {
    $found = @(Get-ChildItem $dir.FullName -Filter '*.wh.cpp' -File)
    if ($found.Count -ne 1 -or $found[0].Name -cne "$($dir.Name).wh.cpp") {
        throw "Expected exactly one source named $($dir.Name).wh.cpp in mods/$($dir.Name)."
    }
    $found[0]
}
foreach ($file in $sources) {
    $id = $file.Name.Substring(0, $file.Name.Length - '.wh.cpp'.Length)
    if ($id -notmatch '^[a-z0-9-]+$') { throw "Invalid mod filename: $($file.Name)" }
    if ($id -cne $file.Directory.Name) { throw "Mod directory and source filename must match: $id" }
    $docPath = Join-Path $file.DirectoryName 'README.md'
    $sourcePath = $file.FullName
    $source = [IO.File]::ReadAllText($sourcePath).Replace("`r`n", "`n")
    $ids = [regex]::Matches($source, '(?m)^//\s+@id\s+([^\s]+)\s*$')
    if ($ids.Count -ne 1 -or $ids[0].Groups[1].Value -cne $id) { throw "Filename and @id must match: $id" }
    $readme = [IO.File]::ReadAllText($docPath).Replace("`r`n", "`n").TrimEnd()
    if ($readme.Contains('*/')) { throw "README contains a C++ comment terminator: $id" }
    $fence = $false
    $lines = foreach ($line in ($readme -split "`n")) {
        if ($line -match '^\s*```') { $fence = -not $fence; $line; continue }
        if ($fence) { $line; continue }
        [regex]::Replace($line, '(!?)\[([^\]]*)\]\(([^\s)]+)\)', {
            param($match)
            $target = $match.Groups[3].Value
            if ($match.Groups[1].Value -eq '!' -and $target -match '^https?://' -and
                $target -notmatch '^https://(?:raw\.githubusercontent\.com|i\.imgur\.com)/') {
                throw "Windhawk does not support this image host: $target"
            }
            if ($target -match '^[a-zA-Z][a-zA-Z0-9+.-]*:|^#') { return $match.Value }
            $localPath = ($target -split '#', 2)[0]
            if (-not (Test-Path -LiteralPath (Join-Path (Split-Path $docPath -Parent) $localPath))) {
                throw "Broken README link: $id -> $target"
            }
            $base = [Uri]"https://github.com/chu0n/windhawk-mods/blob/main/mods/$id/README.md"
            $url = [Uri]::new($base, $target).AbsoluteUri
            if ($match.Groups[1].Value -eq '!') {
                $url = $url.Replace('https://github.com/chu0n/windhawk-mods/blob/main/', 'https://raw.githubusercontent.com/chu0n/windhawk-mods/main/')
            }
            return $match.Groups[1].Value + '[' + $match.Groups[2].Value + '](' + $url + ')'
        })
    }
    $readme = $lines -join "`n"
    $pattern = '(?s)// ==WindhawkModReadme==\n/\*.*?\*/\n// ==/WindhawkModReadme=='
    if ([regex]::Matches($source, $pattern).Count -ne 1) { throw "Expected exactly one README block: $id" }
    $block = "// ==WindhawkModReadme==`n/*`n$readme`n*/`n// ==/WindhawkModReadme=="
    $updated = [regex]::Replace($source, $pattern, [System.Text.RegularExpressions.MatchEvaluator]{ param($match) $block })
    if ($Check) {
        if ($updated -cne $source) { throw "Embedded README is stale: $id" }
    } elseif ($updated -cne $source) {
        [IO.File]::WriteAllText($sourcePath, $updated, [Text.UTF8Encoding]::new($false))
    }
}
Write-Output $(if ($Check) { 'Embedded READMEs match repository documentation.' } else { 'Embedded READMEs synchronized.' })
