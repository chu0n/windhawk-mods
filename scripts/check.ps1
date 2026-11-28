param([string]$Cli = "$env:ProgramFiles\Windhawk\windhawk-cli.exe")
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
& (Join-Path $PSScriptRoot 'sync-readmes.ps1') -Check
if (-not (Test-Path -LiteralPath $Cli)) { throw 'Windhawk 2.0 CLI is required for strict source validation; supply -Cli for a custom install.' }
$modDirs = Get-ChildItem (Join-Path $root 'mods') -Directory | Sort-Object Name
if (-not $modDirs.Count) { throw 'No mod directories found under mods/.' }
foreach ($dir in $modDirs) {
    $source = Join-Path $dir.FullName "$($dir.Name).wh.cpp"
    if (-not (Test-Path -LiteralPath $source)) { throw "Missing mod source: $source" }
    & $Cli source meta $source --strict --json
    if ($LASTEXITCODE -ne 0) { throw "Windhawk rejected metadata/settings: $($dir.Name)" }
}
Write-Output 'All mod metadata/settings passed Windhawk strict validation. This is not a runtime test.'
