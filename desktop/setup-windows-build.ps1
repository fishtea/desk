[CmdletBinding()]
param(
  [string]$VcpkgRoot = $env:VCPKG_ROOT,
  [string]$QtDir = $env:Qt6_DIR
)
$ErrorActionPreference = 'Stop'
if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) { throw '请在 VS 2022 x64 Native Tools Prompt 中运行。' }
if (-not $VcpkgRoot -or -not (Test-Path (Join-Path $VcpkgRoot 'vcpkg.exe'))) { throw '未找到 VCPKG_ROOT/vcpkg.exe。' }
$manifestRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
& (Join-Path $VcpkgRoot 'vcpkg.exe') install --triplet x64-windows --x-manifest-root=$manifestRoot
if ($LASTEXITCODE -ne 0) { throw 'vcpkg manifest 安装失败。' }
if (-not $QtDir) { Write-Warning '未设置 Qt6_DIR；请安装 Qt 6 MSVC 2022 x64 并设置 Qt6_DIR。' }
Write-Output 'Windows C++ 发布环境依赖准备完成。下一步运行 build-release.ps1。'
