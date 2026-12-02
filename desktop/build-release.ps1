[CmdletBinding()]
param(
  [string]$QtDir = $(if ($env:Qt6_DIR) { $env:Qt6_DIR } elseif (Test-Path 'D:\Qt\6.12.1\msvc2022_64') { 'D:\Qt\6.12.1\msvc2022_64' } else { '' }),
  [string]$VcpkgToolchain = $(if ($env:VCPKG_INSTALLATION_ROOT) { Join-Path $env:VCPKG_INSTALLATION_ROOT 'scripts/buildsystems/vcpkg.cmake' } else { '' }),
  [string]$BuildDir = '',
  [string]$Generator = 'Ninja Multi-Config'
)
$ErrorActionPreference = 'Stop'
if ([string]::IsNullOrWhiteSpace($BuildDir)) { $BuildDir = Join-Path $PSScriptRoot 'build-release' }
& "$PSScriptRoot/tools/verify-feature-matrix.ps1"
& "$PSScriptRoot/tools/verify-native-build.ps1"
& "$PSScriptRoot/tools/verify-native-commands.ps1"
& "$PSScriptRoot/tools/verify-release-metadata.ps1"
if (-not (Get-Command cmake -ErrorAction SilentlyContinue)) { throw '未找到 CMake 3.24+。' }
if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) { throw '未找到 MSVC cl.exe，请在 VS2026 x64 Native Tools Prompt 中运行正式 Release 构建。' }
if (-not (Test-Path $VcpkgToolchain)) { throw "未找到 vcpkg toolchain: $VcpkgToolchain" }
if (-not $QtDir) { Write-Warning '未设置 Qt6_DIR；请在 Qt 环境或 CI 中提供 Qt 6 CMake 路径。' }

if ($Generator -like 'Ninja*' -and -not (Get-Command ninja.exe -ErrorAction SilentlyContinue)) { throw '未找到 Ninja，请将 Qt Tools/Ninja 加入 PATH。' }
$qtArgs = @()
if ($QtDir) { $qtArgs += "-DQt6_DIR=$(Join-Path $QtDir 'lib/cmake/Qt6')" }
$overlayPorts = Join-Path $PSScriptRoot 'vcpkg-overlays'
cmake -G $Generator -S $PSScriptRoot -B $BuildDir -DCMAKE_TOOLCHAIN_FILE="$VcpkgToolchain" -DVCPKG_OVERLAY_PORTS="$overlayPorts" -DCMAKE_BUILD_TYPE=Release -DAI_FILE_MANAGER_WITH_QT=ON -DAI_FILE_MANAGER_WITH_NATIVE_ENGINES=ON @qtArgs
cmake --build $BuildDir --config Release --parallel
ctest --test-dir $BuildDir -C Release --output-on-failure
$exe = Join-Path $BuildDir 'Release/ai-file-manager.exe'
if (-not (Test-Path $exe)) { throw "缺少主程序: $exe" }
$nativeEngine = Join-Path $BuildDir 'Release/engines/ai-native-engine.exe'
if (-not (Test-Path $nativeEngine)) { throw "缺少原生 C++ 引擎: $nativeEngine" }
$capabilities = & $nativeEngine engine-capabilities
if ($LASTEXITCODE -ne 0 -or $capabilities.Count -lt 20) { throw '原生引擎能力自检失败或能力清单为空。' }
Write-Host ("原生引擎能力自检通过：{0} 项" -f $capabilities.Count)
$windeployqt = Get-Command windeployqt.exe -ErrorAction SilentlyContinue
if (-not $windeployqt) { throw '未找到 windeployqt.exe，请确认 Qt MSVC 环境已加入 PATH。' }
& $windeployqt.Source --release --no-translations --compiler-runtime $exe
cpack --config "$BuildDir/CPackConfig.cmake" -C Release
Write-Host "Release 构建与测试完成：$BuildDir"
