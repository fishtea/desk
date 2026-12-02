> **正式版说明**：本文早期方案中的 Qt/C++ 仅为历史候选，不适用于当前正式版。当前唯一正式实现路线是 `desktop/` 下的 C++20 + Qt 6 + 原生 C/C++ 库。

# AI 文件管家：基于开源组件的完整替换实施方案

> 版本：V1.0 方案稿；日期：2026-12-01；首发平台：Windows 10/11 x64。

## 1. 产品结论

没有一个开源项目能完整覆盖“自然语言文件操作、PDF 全套处理、本地语义检索、撤销事务和 Windows 集成”。正式版采用 **Qt 6 桌面壳 + C++ 文件操作内核 + 原生 C/C++ 库 + 本地模型**，不直接 Fork 单一项目。

模型只生成受限的结构化计划，不能直接调用文件系统。所有改名、移动、删除、覆盖和外发操作都由受控执行器完成，并经过预览、权限检查、用户确认和可撤销日志。

## 2. 开源替换矩阵

| 能力 | 推荐项目/实现 | 许可证 | 集成方式 | 版本 |
|---|---|---|---|---|
| 桌面壳、托盘、快捷键 | Qt 6 / Qt Quick | Apache-2.0 | Qt 6 + QML/C++；Windows 右键菜单由安装器注册 | Qt 6.x |
| 本地模型 | [ollama/ollama](https://github.com/ollama/ollama) | MIT | 本地 HTTP；统一 ModelProvider | 固定版本 |
| 低配/多模态模型 | [mudler/LocalAI](https://github.com/mudler/LocalAI)、[ggml-org/llama.cpp](https://github.com/ggml-org/llama.cpp) | MIT/需核对 | 可选 sidecar | 固定版本 |
| PDF 合并、拆分、加密 | [qpdf/qpdf](https://github.com/qpdf/qpdf)、[pdfcpu/pdfcpu](https://github.com/pdfcpu/pdfcpu) | Apache-2.0 | 受限子进程或适配器 | 固定二进制 |
| PDF 预览 | [mozilla/pdf.js](https://github.com/mozilla/pdf.js) | Apache-2.0 | WebView 内嵌 | 固定版本 |
| PDF 编辑/批注 | [Hopding/pdf-lib](https://github.com/Hopding/pdf-lib) | MIT | 前端生成增量 PDF | 固定版本 |
| OCR | [ocrmypdf/OCRmyPDF](https://github.com/ocrmypdf/OCRmyPDF) + Tesseract | MPL-2.0 | 临时目录 sidecar，完成后原子替换 | 固定版本 |
| 文档解析 | [apache/tika](https://github.com/apache/tika) | Apache-2.0 | 按需启动；常见格式优先原生解析 | 固定版本 |
| 全文检索 | SQLite FTS5 或 [quickwit-oss/tantivy](https://github.com/quickwit-oss/tantivy) | MIT | 本地加密索引 | P0 |
| 向量检索 | [qdrant/qdrant](https://github.com/qdrant/qdrant)、[qdrant/fastembed](https://github.com/qdrant/fastembed) | Apache-2.0 | P1 独立 worker | P1 |
| 压缩/解压 | 7-Zip/libarchive adapter；[peazip/PeaZip](https://github.com/peazip/PeaZip)仅作参考 | LGPL/GPL 风险需核对 | 参数白名单、临时目录 | P0 |
| 恶意文件扫描 | [Cisco-Talos/clamav](https://github.com/Cisco-Talos/clamav) | GPL-2.0 | 独立进程/可选安装；不静态链接 | P0 |
| 本地问答/RAG 参考 | [Mintplex-Labs/anything-llm](https://github.com/Mintplex-Labs/anything-llm) | MIT | 参考 workspace/RAG，不当文件执行器 | P1 |
| 文档归档参考 | [paperless-ngx/paperless-ngx](https://github.com/paperless-ngx/paperless-ngx)、[tagspaces/tagspaces](https://github.com/tagspaces/tagspaces) | GPL-3.0/AGPL-3.0 | 只参考数据模型和交互 | P1 |
| 复杂知识库参考 | [infiniflow/ragflow](https://github.com/infiniflow/ragflow) | Apache-2.0 | P2 独立部署 | P2 |

GitHub 检索到的主要仓库状态：AnythingLLM 约 6.9 万 stars、MIT；Stirling-PDF 约 9.8 万 stars，但仓库包含目录级许可证；Paperless-ngx GPL-3.0；TagSpaces AGPL-3.0；OCRmyPDF MPL-2.0；LocalAI MIT；Ollama MIT；Tika Apache-2.0；RAGFlow Apache-2.0；Dify 是带附加条件的 Apache 2.0 变体，不建议嵌入桌面产品。stars 和更新时间只作为活跃度信号，正式引入前必须固定 commit、生成 SBOM 并复核许可证。

## 3. 总体架构

~~~mermaid
flowchart LR
 UI[Qt/QML] --> IPC[C++ IPC]
 IPC --> POLICY[权限与目录白名单]
 IPC --> PLANNER[Planner JSON 计划]
 PLANNER --> MODEL[Ollama/LocalAI]
 PLANNER --> PREVIEW[Dry-run 预览]
 PREVIEW --> EXEC[C++ 事务执行器]
 EXEC --> JOURNAL[操作日志/撤销]
 EXEC --> FS[文件系统/回收站]
 EXEC --> SIDE[工具适配器]
 SIDE --> PDF[qpdf/pdf-lib/PDF.js/OCRmyPDF]
 SIDE --> DOC[Tika/原生解析]
 SIDE --> ARC[7-Zip/libarchive]
 SIDE --> AV[ClamAV 隔离]
 INDEX[索引 Worker] --> FTS[SQLite FTS5/Tantivy]
 INDEX --> VEC[可选向量索引]
~~~

四类边界：可信核心（权限、校验器、执行器、journal）；不可信输入（文件内容、压缩包文件名、模型输出）；工具沙箱（超时、资源限制、临时目录）；可替换模型层（本地/云端实现统一接口）。

## 4. 核心任务协议

Planner 只能返回 JSON，禁止返回 shell 命令、任意路径或任意工具名：

~~~json
{
  "schema_version": "1.0",
  "intent": "merge_encrypt_archive",
  "inputs": [{"path": "C:\\Users\\me\\Desktop\\合同A.pdf", "authorized": true}],
  "steps": [
    {"id": "s1", "type": "pdf.merge", "output": "合同合集.pdf"},
    {"id": "s2", "type": "pii.detect", "mode": "preview"},
    {"id": "s3", "type": "pdf.redact", "output": "合同合集-脱敏.pdf"},
    {"id": "s4", "type": "archive.create", "format": "zip", "encryption": "aes256"}
  ],
  "confirmation": {"risk": "high", "requires_user_click": true, "overwrite": false}
}
~~~

每个步骤实现 plan → validate → execute → verify → undo。校验器拒绝路径穿越、符号链接逃逸、未授权目录、未声明网络访问、覆盖输入、未确认删除/外发、Zip Slip、压缩炸弹和来自文件内容的提示词注入。

## 5. P0 首版范围

### 对话与文件操作

- 主窗口、历史会话、拖拽多文件/文件夹、托盘、Ctrl+Space、资源管理器右键入口。
- 只读任务自动运行；改名/移动一次确认；删除/覆盖/外发二次确认。
- 所有变更先显示步骤、文件清单、预计输出和风险；默认生成新文件。
- 队列显示进度、当前步骤、取消和可读失败原因。
- journal 保存任务 ID、输入/输出哈希、路径、工具版本、时间和确认记录。
- 删除只进入回收站；撤销前校验文件哈希，外部变更时停止并提示。

### PDF

合并、拆分、页面重排/旋转、压缩、加密、权限、水印、OCR、PDF.js 预览、批注/高亮、签名图层、表格导出 CSV/XLSX。问答引用必须绑定页码和文本片段。合同抽取先支持金额、日期、期限、违约、解约和管辖等规则化字段，必须附“AI 分析仅供参考，不构成法律意见”。

### 本地索引和搜索

用户选择目录和排除目录；watcher 增量更新；提取指纹、时间、作者、MIME、文本、页码；PDF/图片走 OCR；文本写入 FTS5/Tantivy。索引使用 DPAPI/SQLCipher 保护并可一键清除。P0 支持关键词、路径、类型、时间、大小、作者过滤，显示高亮片段和页码。

### 压缩和安全扫描

压缩/解压参数由代码白名单生成；解压前限制展开大小、文件数、嵌套层级并检查绝对路径和 .. 路径。ClamAV 扫描高危文件后放入隔离区，保留哈希、引擎版本和报告，不自动删除。“未发现已知特征”不等于绝对安全。

## 6. P1/P2

**V1.5（上线后 1—3 个月）**：智能分类与重命名、多文档问答、项目知识库、合同版本差异、PDF 翻译、敏感信息脱敏、任务模板、本地向量索引。

**V2.0（6—9 个月）**：自定义工作流 DSL、定时/文件夹触发、文件保险箱、Windows Hello、安全擦除、音视频转写、团队版、共享知识库、管理员策略、macOS/ARM64。

## 7. 隐私与安全

默认离线。云端增强前显示发送内容、目标服务、留存/训练政策、费用和撤销方式；提供“永不云端/逐次询问/本会话允许”。云端前执行识别、用户预览、替换或哈希、发送、清理临时明文。日志默认只记录哈希和操作类型，不记录完整文档内容。

目录使用 allowlist；读取、写入、工具执行、网络访问、外发分别建 capability。Planner 没有文件系统句柄，只有 Executor 可读写。Qt 主进程与原生 C++ 引擎进程分离，sidecar 限制环境变量、权限、时间、内存和磁盘，并在退出后清理临时目录。更新包签名，发布生成 SBOM。

## 8. 许可证策略

将代码分成 app-core、adapters、third_party 三层。Apache/MIT/BSD/MPL 保留版权和许可证；MPL 修改文件提供对应源代码。ClamAV、Paperless、LibreOffice、TagSpaces 等 GPL/AGPL 组件不静态链接进闭源主程序，优先独立进程或可选安装，并由法务确认是否触发衍生作品义务。Stirling-PDF、Dify 按目录和完整 LICENSE 复核，不能只看 GitHub 自动识别字段。生产构建固定 commit，不跟随 main；发布前输出 NOTICE、SBOM 和 license report。模型权重许可证另行登记。

## 9. 推荐仓库结构

~~~text
ai-file-manager/
  apps/desktop/
  crates/core-policy/
  crates/task-protocol/
  crates/executor/
  crates/indexer/
  crates/secrets/
  services/planner/
  services/sidecars/
  packages/ui/
  tests/golden/
  third_party/
  docs/
~~~

## 10. 2—3 个月交付排期

| 周期 | 工作 | 验收 |
|---|---|---|
| 第 1—2 周 | Qt、托盘、快捷键、目录授权、IPC、TaskPlan Schema | 未授权目录和任意命令均被拒绝 |
| 第 3—5 周 | dry-run、确认、队列、取消、journal、撤销；接入 qpdf/pdf-lib/PDF.js/OCRmyPDF | 强杀/断电不损坏源文件；PDF 可独立打开 |
| 第 6—8 周 | watcher、FTS、Ollama 摘要/问答、ClamAV、隔离、压缩炸弹防护、隐私设置 | 搜索 P95 < 1 秒；引用可定位；注入样本不触发文件操作 |
| 第 9—10 周 | 五个场景打磨、低配模式、可访问性、安装包签名、SBOM | 合同打包、论文整理、发票提取、找回文件、空间分析可端到端完成 |

## 11. 测试门槛和指标

必须覆盖：路径穿越、符号链接、权限不足、文件占用、磁盘满、断电恢复、并发修改、提示词注入、伪造工具调用、Zip Slip、压缩炸弹、损坏/加密 PDF、中文字体、增量索引、索引清除和云端授权绕过。

性能目标：空闲内存低于 300MB（不含模型）；搜索 P95 小于 1 秒；后台索引不阻塞前台。建立 100—300 份脱敏样本，评测 OCR、表格单元格、PII 召回、引用定位和摘要人工评分。

## 12. 第一批开发任务

1. 建立 TaskPlan v1 JSON Schema 和风险动作白名单。
2. 完成“选择文件 → 预览 → 复制到输出目录 → 撤销”的 Qt/C++ 闭环。
3. 接入 qpdf、OCRmyPDF、Ollama，固定版本并写健康检查。
4. 用 30 份脱敏样本建立摘要、页码引用、OCR 和表格基线。
5. 生成源码、二进制、模型、病毒库、字体和安装器的许可证清单。
6. 完成提示词注入、Zip Slip、路径穿越和强杀恢复测试。

该方案把原始功能清单转换为开源组件、清晰的自研边界和可验收的交付阶段；首版竞争力集中在本地优先、可预览、可撤销和透明审计。






