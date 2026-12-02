#include "task_plan.h"
#include <algorithm>
#include <initializer_list>

namespace aifm {
static bool has(const std::string& text, const std::string& key) { return text.find(key) != std::string::npos; }
static bool any(const std::string& text, std::initializer_list<const char*> keys) {
    for (const auto* key : keys) if (has(text, key)) return true;
    return false;
}
std::string risk_name(Risk risk) { return risk == Risk::High ? "high" : risk == Risk::Write ? "write" : "read"; }
TaskPlan plan_from_text(const std::string& text, const std::vector<std::string>& inputs) {
    TaskPlan plan; plan.intent = text; plan.inputs = inputs; int n = 0;
    auto add = [&](const char* type, const char* desc, Risk risk) { plan.steps.push_back({"step-" + std::to_string(++n), type, desc, risk}); if (risk != Risk::Read) plan.requires_user_click = true; };
    if (any(text, {"搜索", "查找", "合同", "发票", "search", "find", "invoice", "contract"}))
        add("file.search", "在已授权目录中搜索文件", Risk::Read);
    if (any(text, {"摘要", "总结", "summary", "summarize"}))
        add("document.summarize", "提取文档摘要（答案附引用位置）", Risk::Read);
    if (any(text, {"问答", "询问", "question", "ask"}))
        add("document.ask", "基于选中文档回答问题（答案附引用位置）", Risk::Read);
    if (any(text, {"翻译", "translate"}))
        add("document.translate", "翻译文档或选中文本", Risk::Write);
    if (any(text, {"合并", "merge"})) add("pdf.merge", "合并选中的 PDF 文件", Risk::Write);
    if (any(text, {"拆分", "split"})) add("pdf.split", "拆分 PDF 页面", Risk::Write);
    if (any(text, {"ocr", "识别文字", "扫描件"})) add("document.ocr", "对文档或图片执行 OCR", Risk::Write);
    if (any(text, {"加密", "密码", "encrypt", "password"})) add("document.encrypt", "加密输出文件并设置访问密码", Risk::High);
    if (any(text, {"脱敏", "涂黑", "打码", "redact"})) add("document.redact", "永久移除敏感内容并生成新文件", Risk::High);
    if (any(text, {"重命名", "改名", "rename"})) add("file.rename", "按预览结果批量重命名文件", Risk::Write);
    if (any(text, {"整理", "分类", "organize", "categorize"})) add("file.organize", "按计划整理文件到目标目录", Risk::Write);
    if (any(text, {"压缩", "打包", "zip", "archive"})) add("archive.create", "创建压缩包", Risk::Write);
    if (any(text, {"解压", "extract", "unzip"})) add("archive.extract", "在隔离目录检查后解压文件", Risk::Write);
    if (any(text, {"删除", "清理", "delete", "clean"})) add("file.trash", "移入应用回收区", Risk::High);
    if (plan.steps.empty()) add("assistant.clarify", "需要指定文件和目标", Risk::Read);
    return plan;
}
}







