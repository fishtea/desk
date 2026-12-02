# AI 文件管家 1.0.0 Windows 发布手册

## 构建环境

使用 Windows 10/11 x64、Visual Studio 2022（Desktop development with C++）、Windows SDK、CMake 3.24+、vcpkg 和 Qt 6 MSVC 2022 x64。打开 **x64 Native Tools Command Prompt for VS 2022**，确认 `cl.exe`、`cmake.exe`、`vcpkg.exe` 和 `windeployqt.exe` 可用。

## 构建

```powershell
cd D:\Desktop\ceshi\desktop
$env:VCPKG_ROOT = 'C:\vcpkg'
$env:Qt6_DIR = 'C:\Qt\6.7.3\msvc2022_64\lib\cmake\Qt6'
.\setup-windows-build.ps1
.\build-release.ps1
```

脚本会先执行功能矩阵、C++ 边界、命令能力和版本元数据审计，然后配置 `Visual Studio 17 2022` x64，编译 Qt 桌面程序和原生引擎，运行 CTest，执行 `engine-capabilities` smoke check，最后生成 CPack 包。

## 签名

```powershell
.\sign-release.ps1 -CertificateThumbprint '<代码签名证书指纹>'
```

签名脚本使用 SHA-256 和 RFC 3161 时间戳，并对每个 EXE/DLL/安装包执行验证，同时生成 `SHA256SUMS.txt`。

## 发布验收

在干净 Windows 10/11 虚拟机验证安装、首次索引、离线模式、文件拖拽、执行预览/确认/撤销、PDF/OCR、压缩安全、升级、卸载和数据清除。只有构建、CTest、安装包、签名和隐私审计全部通过，才可对外发布。
