# AI 文件管家

AI 文件管家是一款面向 Windows 的本地优先文件处理工具。用户可以用自然语言描述文件任务，在执行前查看计划和风险，确认后由 C++ Core 完成整理、检索、PDF、压缩和安全处理，并通过操作日志支持撤销。

## 项目状态

当前仓库处于 Windows C++/Qt 正式版开发阶段，主实现位于 [`desktop/`](desktop/)。核心安全流程和原生引擎命令已经具备，发布前仍需要在干净的 Windows 10/11 环境完成安装、升级、卸载、签名和数据清除验收。

## 主要能力

- **任务编排**：自然语言输入、任务计划预览、风险分级确认、取消、失败回滚和成功后撤销。
- **文件整理**：按扩展名生成分类预览，移动文件时处理重名，默认不覆盖目标文件。
- **本地索引**：SQLite 文件索引、目录变更监听、路径关键词搜索、SHA-256 重复文件分组和增量更新。
- **PDF 与文档**：PDF 信息读取、文本提取、合并、拆分/提取页面、旋转、删除页面、表单字段读取与填写、脱敏、可见签名标记、PDF 规范化，以及 DOCX 转文本和 CSV 提取。
- **OCR 与知识库**：图片/PDF OCR、本地全文检索、知识库构建与问答、文档摘要。
- **压缩与安全**：ZIP/归档检查、创建和安全解压，ClamAV/Office/PDF 风险检查和隔离区处理。
- **Windows 集成**：Qt 桌面界面、系统托盘、`Ctrl+Space` 全局快捷键、资源管理器右键菜单、崩溃转储和 DPAPI 本地隐私状态。

原生引擎的命令清单可通过以下命令查看：

```powershell
ai-native-engine.exe engine-capabilities
```

## 架构概览

```text
Qt/QML UI
   │  IPC / QtController
   ▼
C++ Core（TaskRuntime、CoreService、AccessPolicy）
   ├─ FileEngine / IndexService / SqliteIndex
   ├─ WorkerBridge（受限调用外部能力）
   └─ OperationJournal（操作记录与撤销）
           │
           ▼
   ai-native-engine.exe
   （libarchive、MuPDF、Tesseract、ONNX Runtime）
```

所有文件写操作都应经过 Core 的授权策略和任务状态机。高风险任务必须先确认，原生引擎不能直接修改任务状态或绕过目录授权。

## 技术栈

- C++20、CMake 3.24+
- Qt 6（Core、Gui、Widgets、QML、Quick、QuickControls2）
- SQLite3、libarchive、MuPDF、Tesseract、Leptonica、ONNX Runtime
- Windows 10/11 x64；推荐 Visual Studio 2022 MSVC 和 Windows SDK

## 本地构建

请在 **x64 Native Tools Command Prompt for VS 2022** 或同等 MSVC 环境中执行。先准备 vcpkg 和 Qt 6 MSVC 2022 x64：

```powershell
cd desktop
$env:VCPKG_ROOT = 'C:\vcpkg'
$env:Qt6_DIR = 'C:\Qt\6.7.3\msvc2022_64\lib\cmake\Qt6'
.\setup-windows-build.ps1
.\build-release.ps1
```

构建脚本会依次执行功能矩阵、原生构建边界、命令分发和版本元数据检查，配置并编译 Qt 桌面程序和原生引擎，运行 CTest，执行 `engine-capabilities` smoke check，并生成 CPack 安装包。

也可以只配置核心构建：

```powershell
cmake -S desktop -B desktop/build `
  -G "Visual Studio 17 2022" -A x64 `
  -DCMAKE_TOOLCHAIN_FILE="$env:VCPKG_INSTALLATION_ROOT/scripts/buildsystems/vcpkg.cmake"
cmake --build desktop/build --config Release
ctest --test-dir desktop/build -C Release --output-on-failure
```

需要完整桌面和原生能力时，追加：

```text
-DAI_FILE_MANAGER_WITH_QT=ON
-DAI_FILE_MANAGER_WITH_NATIVE_ENGINES=ON
```

## 测试与 CI

核心和原生模块测试位于 [`desktop/tests/`](desktop/tests/)，通过 CTest 注册。GitHub Actions 工作流 [`desktop-windows.yml`](.github/workflows/desktop-windows.yml) 在 Windows Server 2022 上执行审计、vcpkg 依赖安装、Qt 构建、CTest、原生引擎能力检查和 CPack 打包。

发布相关文档：

- [`desktop/RELEASE_RUNBOOK.md`](desktop/RELEASE_RUNBOOK.md)：Windows 构建、签名和验收步骤
- [`desktop/packaging/README.md`](desktop/packaging/README.md)：CPack 和发布门禁
- [`desktop/THIRD_PARTY_NOTICES.md`](desktop/THIRD_PARTY_NOTICES.md)：第三方组件与许可证核对
- [`desktop/README.md`](desktop/README.md)：原生命令和实现细节

## 隐私与安全边界

- 文件内容默认在本地处理，云端能力默认关闭。
- 用户必须明确授权目录；路径会规范化并检查 `..` 穿越。
- 改名、移动、删除、覆盖等写操作先生成计划；默认不覆盖原文件。
- PDF 脱敏会物理移除命中文字层；当前 `pdf-sign` 是可审计的可见签名标记，不等同于证书级 PKI 电子签名。
- Windows 隐私状态使用 DPAPI 保护，索引、操作日志和缓存支持由应用统一清除。

## 当前限制

语义向量检索、音视频转写、语音输入、会员支付、服务端许可证签名、设备授权和团队权限尚未完成。正式发布还需要真实代码签名证书、锁定依赖版本及许可证、SBOM，以及干净系统的安装升级卸载测试。

## 许可证

仓库当前未声明统一开源许可证。发布前请根据 [`desktop/THIRD_PARTY_NOTICES.md`](desktop/THIRD_PARTY_NOTICES.md) 核对 Qt、MuPDF 及其他依赖的授权条件，并补充项目许可证和版权信息。
