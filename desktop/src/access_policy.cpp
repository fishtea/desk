#include "access_policy.h"
#include <algorithm>
#include <cwctype>

namespace aifm {
bool AccessPolicy::authorize_directory(const std::filesystem::path& root) {
    std::error_code ec; const auto canonical = std::filesystem::weakly_canonical(root, ec);
    if (ec || !std::filesystem::is_directory(canonical, ec)) return false;
    if (std::find(directories_.begin(), directories_.end(), canonical) == directories_.end()) directories_.push_back(canonical);
    return true;
}
bool AccessPolicy::is_allowed(const std::filesystem::path& path) const {
    std::error_code ec; const auto canonical = std::filesystem::weakly_canonical(path, ec); if (ec) return false;
    return std::any_of(directories_.begin(), directories_.end(), [&](const auto& root) {
        auto root_text = root.native(); auto path_text = canonical.native();
#ifdef _WIN32
        std::transform(root_text.begin(), root_text.end(), root_text.begin(), [](wchar_t c) { return std::towlower(c); });
        std::transform(path_text.begin(), path_text.end(), path_text.begin(), [](wchar_t c) { return std::towlower(c); });
#endif
        if (path_text.size() < root_text.size() || path_text.compare(0, root_text.size(), root_text) != 0) return false;
        return path_text.size() == root_text.size() || path_text[root_text.size()] == std::filesystem::path::preferred_separator;
    });
}
}







