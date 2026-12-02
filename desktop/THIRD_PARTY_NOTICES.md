# 第三方组件清单

正式构建通过 `desktop/vcpkg.json` 固定依赖版本，并在发布流水线中生成 SBOM。发行前必须从实际锁定版本导出对应许可证全文。

| 组件 | 用途 | 许可证核对来源 |
|---|---|---|
| SQLite3 | 本地索引、操作日志 | SQLite 公共领域声明 |
| libarchive | ZIP/TAR/归档处理 | libarchive 项目许可证 |
| MuPDF | PDF 读取和文本提取 | MuPDF 商业/AGPL 许可，发行前确认授权 |
| Tesseract | OCR 原生接口 | Apache-2.0 |
| ONNX Runtime | 本地模型推理 | MIT |
| Qt 6 | Windows 桌面 UI | LGPL/GPL 或商业许可，发行前确认授权 |

商业发布门禁：锁定 vcpkg baseline、导出依赖版本和许可证、生成 SPDX/CycloneDX SBOM，并将结果随构建产物归档。
