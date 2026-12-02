# Windows 正式构建环境

- Windows 10/11 x64
- Visual Studio 2022（Desktop development with C++、Windows SDK）
- CMake 3.24+
- vcpkg，使用 `desktop/vcpkg.json` manifest 安装 SQLite、libarchive、MuPDF、Tesseract、ONNX Runtime
- Qt 6.x MSVC 2022 x64（Core、Gui、Qml、Quick、QuickControls2、Widgets/Svg 运行库）
- 原生 C++ 引擎依赖由 vcpkg 提供；不安装 Python 解释器或 Python worker
- `windeployqt.exe`（用于部署 Qt DLL、平台插件和 VC 运行库）
- 正式构建脚本会检查 `cl.exe`；MinGW 不属于正式发布工具链
- CMake 生成器固定为 `Visual Studio 17 2022`，目标架构固定为 x64

推荐在 **x64 Native Tools Command Prompt for VS 2022** 中运行：

```powershell
vcpkg install --triplet x64-windows --x-manifest-root=desktop
.\build-release.ps1
```

也可以在 VS 2022 x64 Native Tools Prompt 中运行 `.setup-windows-build.ps1` 自动安装 manifest 依赖。

发布前必须确认 CTest 通过，再生成 CPack 包、签名 EXE/DLL/安装包，并在干净 Windows 虚拟机验证安装、升级、卸载和数据迁移。
