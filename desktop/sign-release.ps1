[CmdletBinding()]
param(
  [Parameter(Mandatory=$true)][string]$CertificateThumbprint,
  [string]$BuildDir = "$PSScriptRoot/build-release",
  [string]$TimestampUrl = "http://timestamp.digicert.com"
)
$ErrorActionPreference = 'Stop'
$signtool = Get-Command signtool.exe -ErrorAction SilentlyContinue
if (-not $signtool) { throw '未找到 signtool.exe，请在 VS 2022 Developer Prompt 中运行。' }
$certificate = Get-ChildItem Cert:\CurrentUser\My\$CertificateThumbprint -ErrorAction Stop
$files = Get-ChildItem $BuildDir -Recurse -File | Where-Object { $_.Extension -in '.exe','.dll','.msi','.msix','.appx' }
if ($files.Count -eq 0) { throw "未找到待签名文件：$BuildDir" }
foreach ($file in $files) { & $signtool.Source sign /sha1 $certificate.Thumbprint /fd SHA256 /tr $TimestampUrl /td SHA256 $file.FullName; if ($LASTEXITCODE -ne 0) { throw "签名失败：$($file.FullName)" }; & $signtool.Source verify /pa /all $file.FullName; if ($LASTEXITCODE -ne 0) { throw "签名验证失败：$($file.FullName)" } }
$hashFile = Join-Path $BuildDir 'SHA256SUMS.txt'; Get-ChildItem $BuildDir -Recurse -File | Get-FileHash -Algorithm SHA256 | ForEach-Object { "$($_.Hash)  $($_.Path)" } | Set-Content $hashFile -Encoding ASCII
Write-Host "签名和校验清单完成：$hashFile"
