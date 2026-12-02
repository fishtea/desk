#include "document_worker.h"
#include <utility>

namespace aifm {
static std::string native_executable(const std::filesystem::path& engine_dir, const std::string& engine) { return engine == "native-engine" ? (engine_dir / "ai-native-engine.exe").string() : engine; }
bool DocumentWorker::allowed(const std::filesystem::path& path) const { return !policy_ || policy_->is_allowed(path); }
WorkerResult DocumentWorker::pdf_info(const std::filesystem::path& input, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"};
    return bridge_.run(native_executable(engine_dir_, engine), {"pdf-info", input.string()});
}
WorkerResult DocumentWorker::pdf_extract(const std::filesystem::path& input, const std::string& query, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"};
    return bridge_.run(native_executable(engine_dir_, engine), {"pdf-extract", input.string(), query});
}
WorkerResult DocumentWorker::pdf_merge(const std::vector<std::filesystem::path>& inputs, const std::filesystem::path& output, const std::string& engine) const {
    if (!allowed(output)) return {false, -1, {}, "path_not_authorized"};
    std::vector<std::string> arguments{"pdf-merge", output.string()};
    for (const auto& input : inputs) { if (!allowed(input)) return {false, -1, {}, "path_not_authorized"}; arguments.push_back(input.string()); }
    return bridge_.run(native_executable(engine_dir_, engine), arguments);
}
WorkerResult DocumentWorker::ocr_image(const std::filesystem::path& input, const std::string& language, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"};
    return bridge_.run(native_executable(engine_dir_, engine), {"ocr-image", input.string(), language});
}
WorkerResult DocumentWorker::ocr_pdf(const std::filesystem::path& input, const std::string& language, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"};
    return bridge_.run(native_executable(engine_dir_, engine), {"ocr-pdf", input.string(), language});
}
WorkerResult DocumentWorker::risk_pdf(const std::filesystem::path& input, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"};
    return bridge_.run(native_executable(engine_dir_, engine), {"risk-pdf", input.string()});
}
WorkerResult DocumentWorker::risk_office(const std::filesystem::path& input, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"};
    return bridge_.run(native_executable(engine_dir_, engine), {"risk-office", input.string()});
}
WorkerResult DocumentWorker::redact(const std::filesystem::path& input, const std::filesystem::path& output, const std::vector<std::string>& patterns, const std::string& engine) const {
    if (!allowed(input) || !allowed(output)) return {false, -1, {}, "path_not_authorized"};
    std::vector<std::string> args{"pdf-redact", input.string(), output.string()}; args.insert(args.end(), patterns.begin(), patterns.end()); return bridge_.run(native_executable(engine_dir_, engine), args);
}
WorkerResult DocumentWorker::convert_pdf(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& engine) const {
    if (!allowed(input) || !allowed(output)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"convert-pdf", input.string(), output.string()});
}
WorkerResult DocumentWorker::convert_docx(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& engine) const {
    if (!allowed(input) || !allowed(output)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"convert-docx", input.string(), output.string()});
}
WorkerResult DocumentWorker::extract_csv(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& engine) const {
    if (!allowed(input) || !allowed(output)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"extract-csv", input.string(), output.string()});
}
WorkerResult DocumentWorker::pdf_fields(const std::filesystem::path& input, const std::string& engine) const {
    if (!allowed(input)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"pdf-fields", input.string()});
}
WorkerResult DocumentWorker::pdf_fill(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& values_json, const std::string& engine) const {
    if (!allowed(input) || !allowed(output)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"pdf-fill", input.string(), output.string(), values_json});
}
WorkerResult DocumentWorker::pdf_sign(const std::filesystem::path& input, const std::filesystem::path& output, const std::string& text, int page, const std::string& engine) const {
    if (!allowed(input) || !allowed(output)) return {false, -1, {}, "path_not_authorized"}; return bridge_.run(native_executable(engine_dir_, engine), {"pdf-sign", input.string(), output.string(), text, std::to_string(page)});
}
}







