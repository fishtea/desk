param(
    [string]$Plan = ""
)

$ErrorActionPreference = 'Stop'
if ([string]::IsNullOrWhiteSpace($Plan)) {
    $root = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
    $candidate = Get-ChildItem -LiteralPath $root -File -Filter '*.md' |
        Where-Object { $_.Length -gt 30000 } |
        Select-Object -First 1
    if ($null -eq $candidate) { throw "feature plan not found under $root" }
    $Plan = $candidate.FullName
}
if (-not (Test-Path -LiteralPath $Plan)) { throw "feature plan not found: $Plan" }
$text = Get-Content -LiteralPath $Plan -Raw
$ids = [regex]::Matches($text, '\|\s*(\d+\.\d+\.\d+)\s*\|') |
    ForEach-Object { $_.Groups[1].Value } | Select-Object -Unique
if ($ids.Count -ne 127) { throw "expected 127 feature IDs, found $($ids.Count)" }
if ($text -match 'Tauri|Rust TaskPlan|Rust 文件') { throw 'legacy non-C++ architecture reference found' }
Write-Output "Feature matrix OK: $($ids.Count) IDs; C++ architecture references verified."
