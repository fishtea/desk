#include "native_quarantine.h"
#include <string>
namespace aifm {
bool native_quarantine_move(const std::filesystem::path& input, const std::filesystem::path& quarantine_dir, std::filesystem::path& output) {
    std::error_code ec; if (!std::filesystem::is_regular_file(input, ec)) return false; std::filesystem::create_directories(quarantine_dir, ec); if (ec) return false;
    output=quarantine_dir/input.filename(); if (std::filesystem::exists(output, ec)) { for(unsigned i=1;i<100000;++i){auto candidate=quarantine_dir/(input.stem().string()+" ("+std::to_string(i)+")"+input.extension().string()); if(!std::filesystem::exists(candidate,ec)){output=candidate; break;}} }
    std::filesystem::rename(input, output, ec); return !ec;
}
}
