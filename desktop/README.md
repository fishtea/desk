> 正式版运行时只使用 C++20 + Qt 6 和原生 C/C++ 库，不依赖 Python 解释器或 `.py` worker。工作区不保留 Python 实现。

# C++/Qt 正式版主线

## 原生引擎命令边界

开启 `AI_FILE_MANAGER_WITH_NATIVE_ENGINES` 后，`ai-native-engine` 提供纯 C++ 的归档入口：

- `archive-inspect <archive>`：列出归档条目；
- `archive-create <output.zip> <input...>`：创建 ZIP；
- `archive-extract <archive> <output-dir>`：安全解压并拒绝路径穿越。
- `pdf-info <file.pdf>`：通过 MuPDF 原生 API 读取页数。
- `pdf-extract <file.pdf> <query>`：通过 MuPDF 原生 API 提取按页文本并保留页码标记。
- `pdf-merge <output.pdf> <input.pdf...>`：通过 MuPDF 原生 graft 合并页面，先写临时文件，成功后提交输出。
- `ocr-image <image> [language]`：通过 Tesseract + Leptonica 原生 API 输出图片识别文本。
- `ocr-pdf <file.pdf> [language]`：通过 MuPDF 渲染扫描页并由 Tesseract 原生识别，输出带页码文本。
- `pdf-fields <file.pdf>`：原生识别 AcroForm 字段名称和字段类型。
- `pdf-fill <input.pdf> <output.pdf> <json>`：填写常见 AcroForm 文本字段，输出采用临时文件提交。
- `pdf-redact <input.pdf> <output.pdf> <text...>`：搜索并物理移除 PDF 底层文字后生成黑框，输出采用临时文件提交。
- `pdf-sign <input.pdf> <output.pdf> <signer> <page>`：添加可审计的可见签名标记；证书级 PKI 签名仍需密钥链配置。
- `convert-pdf <input.pdf> <output.pdf>`：使用 MuPDF 原生重新写出并规范化 PDF，输出采用临时文件提交。
- `pdf-extract-pages <input.pdf> <output.pdf> <page...>`：按 1 起始页码提取页面并生成新 PDF。
- `pdf-rotate <input.pdf> <output.pdf> <degrees>`：按 90 度倍数旋转全部页面。
- `pdf-delete-pages <input.pdf> <output.pdf> <page...>`：删除指定页面并生成新 PDF，禁止删除全部页面。
- `convert-docx <input.docx> <output.txt>`：读取 DOCX 的 OOXML 文本并输出纯文本；高保真排版转换需后续 Office 引擎。
- `extract-csv <input.csv> <output.tsv>`：通过 C++ 原生解析输出结构化表格文本。
- `search-build <index.tsv> <dir...>` / `search-query <index.tsv> <query>`：建立并查询本地文本索引，查询结果带命中前后文片段。
- 本地索引同时支持 PDF 文本提取，扫描 PDF 会保留文件路径和 `[page N]` 页码标记并参与关键词检索。
- `knowledge-build <name> <output> <file...>`、`knowledge-ask <file> <question>`、`ai-analyze <file> <sentences>`：本地知识库和摘要基础命令。
- `engine-capabilities`：输出当前原生引擎已启用的能力，用于安装包诊断。
- `engine-diagnostics`：输出原生依赖、MuPDF、Tesseract 英文语言包和 ONNX Runtime 的运行时状态。
- `certificate-diagnostics`：在 Windows 证书库 `MY` 中枚举证书并报告是否存在私钥，供后续 PKI 签名选择。
- `hardware-diagnostics`：读取 Windows 架构、逻辑处理器和物理内存，供本地模型和轻量模式选择。

这些命令使用 libarchive，核心不会启动解释器或加载脚本。

此目录是商业化 Windows 版本的主工程，使用 C++20、CMake 和 Qt 6。

正式版唯一实现主线为 C++20 + Qt 6 + CMake；历史原型不参与构建、运行或发布，正式包不包含 Python 解释器、Python 脚本或 Python worker。

已定义正式版 Core 的协议边界：`core_protocol.h`、`task_plan.h`、`operation_journal.h`。Qt UI 只能提交计划和确认结果，不能直接访问文件；所有写操作必须经过 Core 的任务执行和日志接口。

操作日志已提供 `SqliteJournal` 实现：数据库启动时自动创建 `operation_journal` 表，支持追加任务记录和标记撤销。若发行环境未提供 SQLite 开发库，CMake 会暂不编译该实现，正式构建流水线必须将 SQLite 作为锁定依赖提供。

IPC 协议已定义在 `ipc_protocol.h`：请求/响应带 `request_id`，任务状态覆盖预览、确认、执行、成功、失败、取消和撤销；计划和错误响应使用版本化 JSON。Qt UI、C++ Core 和侧车进程必须只通过该协议通信。

`task_runtime.h`/`.cpp` 已将状态转换收敛到 Core：高风险计划必须先确认，只有运行中任务可以成功或失败，只有成功任务可以撤销，取消和非法状态转换会被拒绝。

Qt 构建开启 `-DAI_FILE_MANAGER_WITH_QT=ON` 后会启动 `qml/Main.qml` 主窗口，包含对话入口、计划预览、风险提示、执行和撤销入口。界面按钮目前通过协议边界预留给 C++ Core，实际文件任务不会绕过 Core 直接执行。

当前 QML 已通过 `QtController` 调用 C++ Core：输入文本会生成 `TaskPlan`，高风险计划进入待确认状态，执行/完成/撤销均由 `TaskRuntime` 校验状态转换。真实文件引擎接入后只需替换执行回调，不需要改动 UI 的安全流程。

`FileEngine` 已实现第一条真实闭环：按扩展名生成整理预览、创建分类目录、执行移动、自动处理重名、发生错误时回滚已完成动作，并支持按动作日志反向撤销。默认不覆盖目标文件。

`FileIndex` 现在记录文件大小和内容指纹，支持路径关键词检索与重复文件分组。Windows 正式版通过 CNG/BCrypt 计算 SHA-256，并链接系统 `bcrypt`；发布验收仍需加入大文件分块和增量缓存测试。

`DirectoryWatcher` 使用 Windows `ReadDirectoryChangesW` 监听新增、删除、修改和重命名事件，通过回调交给增量索引层；停止监听时会取消 IO、关闭句柄并等待线程退出。

`SqliteIndex` 提供生产索引落点：文件事件可执行 upsert/remove，支持路径关键词搜索和按 SHA-256 指纹查询重复组。SQLite 是正式版必需依赖，通过 `desktop/vcpkg.json` 锁定；数据库表和索引会自动创建。

`IndexService` 已完成首次扫描与监听的组合：启动时递归建立 SQLite 索引，随后由 `DirectoryWatcher` 将新增、修改、删除和重命名事件转为 upsert/remove；提供搜索和重复文件查询，并在停止时安全关闭监听。

重命名事件现在保留旧路径和新路径，`IndexService` 会先删除旧索引再写入新索引，避免重命名后数据库残留失效路径。

索引事件现在通过线程安全队列交给后台 worker 处理；系统监听线程只负责收集事件，SHA-256 和 SQLite 写入不会阻塞 `ReadDirectoryChangesW`。停止服务时会先停止监听、唤醒 worker，并清空剩余事件后再退出。

worker 每 250ms 将队列按路径合并，只处理同一路径的最后一次变化，再批量执行 SQLite 更新；这会显著减少 Office 保存、解压和批量复制产生的重复事件。

`CoreService` 已将任务状态机、文件整理引擎和操作日志串联：整理任务会先生成预览，确认后执行移动；失败自动回滚，成功写入日志，并可撤销最近一次整理。

`AccessPolicy` 负责目录授权和路径边界检查：Core 只允许访问用户明确授权目录及其子路径，使用规范化路径防止 `..` 穿越；写入和高危风险级别统一要求用户确认。正式版应在所有文件引擎入口强制注入该策略。

`ShellIntegration` 提供 Windows 资源管理器右键菜单安装/卸载，写入当前用户注册表，不要求管理员权限；菜单会把选中文件以 `--selected "%1"` 传给正式版主程序。

`GlobalHotkey` 提供 Windows `Ctrl+Space` 全局快捷键注册和回调，注册冲突时返回失败；正式版 UI 可用回调显示悬浮输入条，退出时会注销热键并等待消息线程结束。

`WorkerBridge` 是 C++ 主控到 PDF/OCR/Office 等算法 worker 的受限桥接：C++ 负责创建子进程、参数转义、标准输出采集、超时终止和退出码判断；原生 C++ 引擎不能直接修改任务状态或绕过授权策略。

`DocumentWorker` 已封装 PDF 信息读取、按页文本提取和 PDF 合并；调用前统一检查输入/输出路径授权，调用后只返回结构化 worker 结果，后续可按相同协议接入 OCR、表格提取、脱敏和格式转换。

`DocumentWorker` 现已接入图片 OCR、扫描 PDF OCR 和 PDF 风险扫描，调用参数与原生 C++ 引擎保持一致；所有入口仍受授权目录和 Worker 超时控制。

`ArchiveWorker` 已封装压缩包检查、隔离目录解压和压缩创建，输入、输出目录都经过 `AccessPolicy` 校验，具体 ZIP/7z/RAR 安全规则继续由原生 C++ archive 引擎 执行。

`DocumentWorker` 现在还封装 PDF 底层文字脱敏、PDF/DOCX 转换和表格 CSV 导出；输出路径同样必须经过授权，脱敏调用使用现有真正移除底层文字的 C++ 引擎实现。

`DocumentWorker` 构造时可传入已安装的 engines 目录，生产包不依赖当前工作目录查找外部脚本；安装器只部署 C++ 引擎和其原生依赖，并记录版本。

`SecurityWorker` 已封装 ClamAV 扫描、隔离区移动、PDF 风险检查和 Office 宏/外部对象检查；所有路径经 `AccessPolicy` 校验，安全结果仍由 C++ Core 决定是否允许后续任务执行。

`AiWorker` 已提供本地文档摘要和知识库检索入口，默认 `cloud_allowed=false`；没有明确授权时只允许本地 C++ 引擎，后续云端增强必须由 Core 显式切换并记录数据去向。

`SearchWorker` 已封装全文索引建立和搜索，扫描目录、索引文件和查询请求均经过授权检查；可与 C++ `IndexService` 组合，形成结构化索引加全文内容检索。

`KnowledgeWorker` 已封装项目知识库建立和跨文件提问，文件集合、知识库输出和问题请求均经过授权检查；引擎返回的引用和评分由 C++ Core 原样保留，供 UI 展示来源。

`PrivacyConsent` 提供本地隐私授权和许可证状态：云端默认关闭，授权会记录用途、数据范围和时间；支持撤销云端授权，免费版本地 AI 次数也由 Core 持久化并限制。正式版需将许可证状态替换为签名令牌并接入服务端校验。

隐私状态在 Windows 正式版使用 DPAPI 加密后写入本地；其他平台仅保留开发期明文兼容。DPAPI 密钥由当前 Windows 用户管理，应用卸载前应提供清除本地状态选项。

状态文件损坏、解密失败或格式异常时会安全回退到默认状态并返回加载失败，不会因为配置损坏阻止主程序启动。

`PrivacyConsent::clear_local_state()` 提供本地数据清除入口，正式版设置中心应在用户确认后调用它，并继续清理 SQLite 索引、操作日志、知识库、引擎缓存和崩溃转储。

`LocalDataManager` 提供对 `%LOCALAPPDATA%\\AIFileManager` 数据根目录的统一清除实现，设置中心应在二次确认后调用，并在清除完成后重建空目录和默认配置。

`RuntimeHealth` 提供启动自检：检查原生引擎、数据目录和可选本地 AI 组件，返回结构化错误码；正式版启动界面应显示缺失组件和修复建议，而不是只显示通用启动错误。

CMake 对 MSVC 显式启用 `/utf-8`，确保中文目录分类、Qt 界面文本和错误消息在 Windows Release 构建中保持正确编码。

已完成发布前源文件清单检查：`desktop/src` 中的 29 个 C++ 源文件均已纳入 CMake，未发现漏编译或不存在路径。

`CrashHandler` 在 Windows 未捕获异常时写入本地 minidump，默认只保存调用栈和进程诊断信息，不上传用户文件内容；正式版应在隐私设置中提供转储清理和导出入口。

Qt 正式桌面壳已加入 `QSystemTrayIcon`：程序可常驻 Windows 系统托盘，通过“显示主窗口/退出”菜单管理生命周期；CI 需要安装 Qt QuickControls2 模块。

PDF 高级入口已补齐：表单字段读取、表单填写和签名文字图层均由 C++ 统一授权后调用。正式版还需接入证书签名、签名模板安全存储和证书吊销校验，当前文字图层签名不能作为合规电子签名。

构建要求：C++20 编译器（推荐 Visual Studio 2022 MSVC）和 CMake 3.24+。当前机器的旧 MinGW 不支持 C++20/filesystem，不能作为正式版编译器；Qt 桌面壳在安装 Qt 6 后使用 `-DAI_FILE_MANAGER_WITH_QT=ON` 构建。

`.github/workflows/desktop-windows.yml` 使用 Windows Server 2022、MSVC 2022 和 Qt 6 进行正式构建；生成 Release EXE 后才允许进入安装包和签名流水线。

`app.manifest` 已嵌入 Windows 正式程序：使用当前用户权限运行、支持 Windows 10/11、高 DPI PerMonitorV2 和长路径；文件操作权限全部由 Core 的授权策略控制。

`tests/core_tests.cpp` 已接入 CTest，覆盖高危任务确认、成功后撤销、非法状态转换，以及按扩展名整理的执行、目录移动和撤销回滚；Windows CI 构建后会自动执行这些 Core 回归测试。

`build-release.ps1` 和 `toolchain-requirements.md` 提供 Windows 正式构建入口与环境清单：配置、Release 编译、CTest 和 CPack 必须全部成功后才能进入签名发布。

Windows CI 会把 CPack 生成的 ZIP/NSIS 安装包上传为构建产物，产物名包含提交 SHA，便于审计、下载和回归验证。

`sign-release.ps1` 会使用当前用户证书库的 SHA-256 代码签名证书签名 EXE/DLL/安装包，调用时间戳服务验证签名，并生成 `SHA256SUMS.txt`；正式发布不得跳过签名验证。

Release 脚本会调用 `windeployqt` 部署 Qt 运行库和平台插件，并部署原生 C++ 依赖，确保干净 Windows 机器拥有完整运行时资源。

`RuntimePaths` 从 EXE 所在目录解析原生引擎资源，用户数据写入 `%LOCALAPPDATA%\\AIFileManager`，崩溃转储写入其 `crashes` 子目录；正式版不依赖启动时的当前工作目录。

主程序现在解析资源管理器右键菜单传入的 `--selected` 参数，并在 Qt 输入框中显示选中文件，右键“用 AI 文件管家处理”已经具备完整参数传递链路。

生成 `TaskPlan` 时，选中文件会写入计划的 `inputs` 数组；Core 执行阶段可以直接使用授权后的结构化输入，不需要从自然语言文本重新猜测路径。

Core CTest 已增加 `TaskPlan.inputs` 回归断言，确保右键选中的文件会进入实际任务计划。

当前交付审计见 [RELEASE_STATUS.md](D:\Desktop\ceshi\desktop\RELEASE_STATUS.md)。




