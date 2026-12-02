#include "file_engine.h"
#include "task_runtime.h"
#include "access_policy.h"
#include "privacy_consent.h"
#include <cassert>
#include <filesystem>
#include <fstream>
int main() {
    using namespace aifm; auto plan = plan_from_text("删除文件", {"C:/授权目录/sample.pdf"}); assert(plan.inputs.size() == 1 && plan.inputs.front() == "C:/授权目录/sample.pdf"); assert(plan.requires_user_click); TaskRuntime runtime(plan); assert(runtime.state() == TaskState::AwaitingConfirmation); assert(runtime.confirm()); assert(runtime.start()); assert(runtime.succeed()); assert(runtime.undo()); assert(!runtime.start());
    const auto english = plan_from_text("find and merge PDFs, then encrypt and archive"); assert(english.steps.size() >= 4); assert(english.requires_user_click); const auto license_path = std::filesystem::temp_directory_path() / "aifm-license-state"; PrivacyConsent consent(license_path.string()); assert(consent.activate_license("personal-year", "device-1", "9999999999", 100)); assert(consent.license_active("device-1", "1000")); assert(!consent.license_active("device-2", "1000")); assert(consent.consume_local_ai()); assert(consent.license().local_ai_used == 1); assert(consent.grant_cloud("document-summary", "selected-file")); assert(consent.cloud().enabled); consent.revoke_cloud(); assert(!consent.cloud().enabled); std::filesystem::remove(license_path);
    const auto root = std::filesystem::temp_directory_path() / "aifm-core-test"; std::filesystem::remove_all(root); std::filesystem::create_directories(root); std::ofstream(root / "sample.txt") << "test"; FileEngine engine; const auto proposals = engine.preview_by_extension(root); assert(proposals.size() == 1); const auto result = engine.execute(proposals); assert(result.ok); assert(std::filesystem::exists(root / "文档" / "sample.txt")); assert(engine.undo(result.actions)); assert(std::filesystem::exists(root / "sample.txt")); AccessPolicy policy; assert(policy.authorize_directory(root)); assert(policy.is_allowed(root / "sample.txt")); assert(!policy.is_allowed(root.parent_path() / "outside.txt")); assert(!policy.is_allowed(root / ".." / "outside.txt")); std::filesystem::remove_all(root); return 0;
}
