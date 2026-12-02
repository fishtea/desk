# AI 文件管家 C++ 正式版交付状态

更新时间：2026-12-01

工程版本：1.0.0（商业化正式版主线；最终发布仍需完成 Windows Release 验收门禁）

## 已进入 C++ Core 主线

- Qt/QML Windows 桌面壳与 `QtController`
- TaskPlan、TaskRuntime、IPC JSON 协议
- FileEngine：整理预览、移动、冲突处理、失败回滚、撤销
- AccessPolicy：授权目录、路径规范化、越权拦截
- SHA-256（Windows CNG/BCrypt）文件指纹
- DirectoryWatcher：`ReadDirectoryChangesW`
- IndexService：首次扫描、后台事件队列、路径去重、SQLite 增量索引
- SQLite 操作日志与文件索引
- Windows 右键菜单、全局 `Ctrl+Space`
- DPAPI 隐私授权状态和本地 AI 额度
- WorkerBridge：超时、退出码、标准输出采集
- PDF/OCR/风险/压缩/全文搜索/知识库/本地 AI C++ worker 入口
- CTest Core 基础回归测试
- CPack、Windows manifest、版本资源、CI 和签名脚本
- C++ 任务解析器覆盖中英文常用文件处理意图，并有功能矩阵校验脚本
- Worker 调用统一使用正式安装目录，避免从当前工作目录误加载脚本

## 尚未达到“正式发布完成”的项目

- 本机未完成 MSVC 2022 + Qt 6 + vcpkg 的 Release 构建验证
- 127 项功能尚未逐项自动化验收
- PDF/Office 高保真编辑、证书电子签名、完整翻译和表格识别仍依赖 worker 能力
- 已移除正式构建对 Python sidecar 的依赖，工作区已删除 Python 原型代码
- PDF/OCR/Office/ClamAV 等能力正在迁移为 C++ 原生引擎接口，当前仍需接入并验收对应 C/C++ 库
- 增加 `AI_FILE_MANAGER_WITH_NATIVE_ENGINES` CMake 开关和原生引擎进程边界；未启用时不会伪装成已具备文档处理能力
- vcpkg 已声明 SQLite、libarchive、MuPDF、Tesseract、ONNX Runtime；开启原生引擎时 CMake 会强制探测头文件和库，缺失即配置失败
- 新增 C++ `native_archive`：归档检查、ZIP 创建、安全解压和路径穿越防护，并加入原生归档回归测试目标
- `ai-native-engine` 已提供 `archive-inspect`、`archive-create`、`archive-extract` 三个纯 C++ 命令入口
- 本机未安装 libarchive/MuPDF/Tesseract/ONNX Runtime 开发头文件，原生引擎构建仍需 Windows CI/vcpkg 环境验证
- 新增 C++ `native_security`：宏文档、PDF 脚本标记和归档路径穿越的基础风险扫描，并加入回归测试
- `risk-pdf`/`risk-office` 已统一复用原生 C++ 风险扫描器，Worker 调用链不再存在未分发命令
- 风险扫描增加 1 GiB 文件上限和 4 MiB 前缀读取，避免大文件导致内存峰值
- 新增 `verify-native-build.ps1` 并接入 CI，自动阻止 Python/.py 重新进入正式 C++ 构建路径
- 新增 `verify-native-commands.ps1`，已验证 24 个 Worker 原生命令均有引擎分发；引擎当前没有遗留 Worker pending 命令
- 发布审计已确认原生 C++ 源文件全部纳入 CMake，原生回归测试目标均在原生引擎开关下注册，CI 执行 CTest
- 最新本地审计：纯 C++ 边界、24 个原生命令、127 项矩阵、CMake 源文件清单全部通过；工作区 Python 文件数为 0
- 新增 `THIRD_PARTY_NOTICES.md`，记录原生 C++ 依赖、许可证核对和 SBOM 发布门禁
- `ai-native-engine engine-capabilities` 可输出实际可用能力，便于 UI 和售后诊断安装包完整性
- 新增 MuPDF 原生 `pdf-merge`：由 C++ 直接 graft 多个 PDF 页面并生成新文件，已从 pending 命令列表移除；待 Windows vcpkg/MSVC 环境编译和多页样例验收
- PDF 合并增加正式版事务保护：拒绝输出覆盖输入，先写 `.aifm-partial` 临时文件，失败自动清理，成功后才提交目标文件
- 新增 Tesseract + Leptonica 原生 `ocr-image` 命令，支持语言参数和明确的解码/语言包错误
- `ocr-pdf` 已接入 MuPDF 页面渲染与 Tesseract 原生识别，输出 `[page N]` 引用；待 Windows vcpkg/MSVC 样例 PDF 验收
- 原生安全扫描新增邮箱、手机号、身份证号和银行卡号模式识别，结果进入统一风险等级和审计原因列表
- 新增 `engine-diagnostics` 原生诊断命令，启动后可区分依赖未打包、Tesseract 语言包缺失和 ONNX Runtime 不可用
- 新增 Windows `certificate-diagnostics`：枚举当前用户证书库并报告私钥可用性，为证书级 PDF 签名提供 C++ 安全边界
- 本地全文索引新增 PDF：使用 MuPDF 按页提取文本后写入索引，关键词查询可命中 PDF 内容
- PDF 索引文本增加 `[page N]` 引用标记，搜索/知识库结果可定位到原始页码
- 本地关键词查询增加命中前后文片段，结果卡片无需打开文件即可判断相关性
- 本地搜索支持多词查询并按命中词数量排序，保留纯本地关键词实现，向量语义检索仍单独规划
- 项目知识库构建采用临时文件提交，问答支持大小写不敏感匹配并附 `[source=...]` 来源标记
- 本地全文索引构建改为临时文件完成后提交，扫描中断不会破坏已有索引
- 索引构建拒绝把索引路径放入被扫描目录，避免索引文件被自身递归扫描
- `pdf-fields` 已改为 MuPDF 原生 AcroForm widget 遍历，输出页码、字段标签、类型和值，避免字节正则误识别
- 新增基础 `pdf-fill`：C++ 解析 JSON 并填写常见 AcroForm 文本字段，采用事务式输出；XFA/复杂字段仍待支持
- `pdf-fill` 已改为 MuPDF 原生 widget API（`pdf_set_annot_field_value`），支持压缩/间接对象并刷新字段外观，避免字节替换失效
- 原生命令参数解析增加异常保护，非法 PDF 页码和摘要长度返回结构化错误，不会导致引擎进程崩溃
- `engine-capabilities` 已同步列出全部已实现的 PDF 页面操作、PDF/DOCX 转换、OCR、表单、脱敏、签名和证书诊断能力
- 发布审计脚本新增能力清单覆盖检查，Worker 分发与 `engine-capabilities` 不一致时 CI 直接失败
- CI 新增版本元数据门禁，CMake、CPack 和 Windows 资源文件必须一致为 `1.0.0`
- 本地 `build-release.ps1` 与 Windows CI 使用相同的四项发布前审计，审计失败时不会开始编译
- Release 构建在生成引擎后实际运行 `engine-capabilities`，确认原生 EXE 可启动且能力清单非空
- Windows CI 的安装前 smoke check 同样启动原生引擎并验证能力项数量
- 新增 `hardware-diagnostics`，输出 Windows 架构、逻辑处理器和物理内存，作为本地模型硬件自适应的基础
- 新增 `setup-windows-build.ps1`，在 VS 2022 x64 环境自动执行 vcpkg manifest 依赖安装并提示 Qt 配置
- 新增 `RELEASE_RUNBOOK.md`，固定 1.0.0 Windows 构建、测试、打包、签名和干净系统验收步骤
- Qt 对话入口执行按钮现在必须先有执行计划，增加取消任务入口，避免未预览直接执行
- Qt 主界面新增文件/文件夹拖拽入口，拖入后进入同一授权、预览和确认流程
- 新增 MuPDF 原生 `pdf-redact`：按文本命中创建 Redact annotation 并调用 `pdf_redact_page` 物理移除底层文字，避免仅覆盖显示层
- 新增 MuPDF 原生 `pdf-sign` 可见签名标记，记录签名人和页码；当前明确不是证书级 PKI 签名，后续接入 Windows/PKCS#12 密钥链
- 新增 MuPDF 原生 `convert-pdf` 规范化转换，启用清理、压缩和垃圾回收选项并采用事务式输出
- 新增 libarchive 原生 DOCX→TXT 转换，读取 `word/document.xml` 并解码常见 XML 实体；高保真 Office 转换仍待实现
- DOCX→TXT 提取补齐段落/换行/制表符和 ASCII 数字 XML 实体解码，提升合同与论文文本检索质量
- DOCX→TXT 输出改为临时文件写入后原子提交，处理中断不会留下半成品
- PDF 转换、填写、脱敏和签名统一拒绝输出覆盖输入，防止高危操作破坏原文件
- ZIP 创建统一采用临时文件提交，拒绝输出与输入相同，并对缺失输入返回明确错误
- ZIP 检查和解压增加 100,000 条目与 8 GiB 累计展开大小限制，超限返回 `archive_limits_exceeded`
- ZIP 解压改为临时目录完整成功后提交，目标目录已存在时拒绝覆盖，避免产生半解压结果
- 商业化许可证底座新增 C++ 激活、设备绑定、到期校验和本地 AI 额度设置，状态继续使用 Windows DPAPI 保护
- 云端授权、撤销和本地 AI 额度消耗改为保存成功后提交，DPAPI/磁盘失败不会造成内存状态漂移
- 新增 MuPDF 原生 `pdf-extract-pages`，支持按页码提取、范围校验和事务式输出
- 新增 MuPDF 原生 `pdf-rotate`，支持 90 度倍数旋转全部页面并事务式输出
- 新增 `pdf-delete-pages` 页面删除能力，生成保留页集合并禁止输出空 PDF
- 新增 C++ 隔离区移动：唯一命名、目录创建、回归测试和原生 `security-quarantine` 命令
- 新增 C++ CSV 结构化提取命令 `extract-csv` 及回归测试，已接入 `DocumentWorker`
- 新增 C++ 本地文本索引和关键词检索命令，已接入 `SearchWorker` 并加入回归测试
- 新增 C++ 本地知识库构建、关键词问答和文本摘要命令，已接入 `KnowledgeWorker`/`AiWorker`
- Release 脚本与 CI 已强制开启原生引擎，并检查 `Release/engines/ai-native-engine.exe`，避免只生成桌面壳而误报正式构建成功
- 归档解压增加 `SECURE_NODOTDOT`、`SECURE_SYMLINKS`、`SECURE_NOABSOLUTEPATHS` 防护，避免符号链接和绝对路径绕过输出目录
- `ArchiveWorker` 已切换到 `ai-native-engine.exe` 的原生命令协议，不再传递旧脚本命令
- `DocumentWorker::pdf_info` 已切换到 MuPDF 原生 `pdf-info` 命令
- `DocumentWorker::pdf_extract` 已切换到 MuPDF 原生 `pdf-extract` 命令，输出带页码标记的文本引用
- Document/AI/Search/Knowledge/Security Worker 的调用协议已统一为 `ai-native-engine.exe` 原生命令名，移除了旧 `*_service` 路径
- 语义向量检索、音视频转写、语音输入未迁移
- 会员支付、服务端许可证签名、设备授权和团队权限未接入
- 安装包尚未使用真实代码签名证书签名
- 需要在干净 Windows 10/11 虚拟机完成安装、升级、卸载和数据迁移测试

## 发布门槛

只有以下条件全部满足，才能标记为正式版发布：

1. Windows CI Release 构建成功并生成 EXE；
2. CTest 和 127 项功能验收全部通过；
3. CPack 安装包在干净系统安装/升级/卸载通过；
4. EXE、DLL 和安装包签名验证通过；
5. 隐私、云端授权、数据清除和回滚流程通过审计。

