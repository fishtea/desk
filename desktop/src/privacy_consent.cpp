#include "privacy_consent.h"
#include <chrono>
#include <fstream>
#include <sstream>
#include <utility>
#include <filesystem>
#ifdef _WIN32
#include <windows.h>
#include <wincrypt.h>
#pragma comment(lib, "crypt32.lib")
#endif
namespace aifm {
static std::string now_iso() { const auto time = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()); std::ostringstream out; out << time; return out.str(); }
PrivacyConsent::PrivacyConsent(std::string state_file) : state_file_(std::move(state_file)) {}
static std::string serialize(const LicenseState& license, const CloudConsent& cloud) { std::ostringstream out; out << license.plan << '\n' << license.device_id << '\n' << license.expires_at << '\n' << license.local_ai_used << '\n' << license.local_ai_limit << '\n' << (cloud.enabled ? "1" : "0") << '\n' << cloud.purpose << '\n' << cloud.data_scope << '\n' << cloud.granted_at << '\n'; return out.str(); }
static bool deserialize(const std::string& data, LicenseState& license, CloudConsent& cloud) { try { std::istringstream input(data); std::getline(input, license.plan); std::getline(input, license.device_id); std::getline(input, license.expires_at); std::string used, limit, enabled; std::getline(input, used); std::getline(input, limit); std::getline(input, enabled); license.local_ai_used = static_cast<unsigned int>(std::stoul(used.empty() ? "0" : used)); license.local_ai_limit = static_cast<unsigned int>(std::stoul(limit.empty() ? "20" : limit)); cloud.enabled = enabled == "1"; std::getline(input, cloud.purpose); std::getline(input, cloud.data_scope); std::getline(input, cloud.granted_at); return !license.plan.empty(); } catch (...) { license = {}; cloud = {}; return false; } }
bool PrivacyConsent::load() {
    std::ifstream input(state_file_, std::ios::binary); if (!input) return false; std::string encrypted((std::istreambuf_iterator<char>(input)), {});
#ifdef _WIN32
    DATA_BLOB source{static_cast<DWORD>(encrypted.size()), reinterpret_cast<BYTE*>(encrypted.data())}, result{}; if (!CryptUnprotectData(&source, nullptr, nullptr, nullptr, nullptr, 0, &result)) return false; std::string plain(reinterpret_cast<char*>(result.pbData), result.cbData); LocalFree(result.pbData); return deserialize(plain, license_, cloud_);
#else
    return deserialize(encrypted, license_, cloud_);
#endif
}
bool PrivacyConsent::save() const {
    const auto plain = serialize(license_, cloud_);
#ifdef _WIN32
    DATA_BLOB source{static_cast<DWORD>(plain.size()), reinterpret_cast<BYTE*>(const_cast<char*>(plain.data()))}, encrypted{}; if (!CryptProtectData(&source, L"AIFileManager state", nullptr, nullptr, nullptr, 0, &encrypted)) return false; std::ofstream output(state_file_, std::ios::binary | std::ios::trunc); if (!output) { LocalFree(encrypted.pbData); return false; } output.write(reinterpret_cast<char*>(encrypted.pbData), encrypted.cbData); LocalFree(encrypted.pbData); return static_cast<bool>(output);
#else
    std::ofstream output(state_file_, std::ios::binary | std::ios::trunc); if (!output) return false; output.write(plain.data(), static_cast<std::streamsize>(plain.size())); return static_cast<bool>(output);
#endif
}
bool PrivacyConsent::grant_cloud(std::string purpose, std::string data_scope) { const auto previous = cloud_; cloud_ = {true, std::move(purpose), std::move(data_scope), now_iso()}; if (!save()) { cloud_ = previous; return false; } return true; }
void PrivacyConsent::revoke_cloud() { const auto previous = cloud_; cloud_ = {}; if (!save()) cloud_ = previous; }
bool PrivacyConsent::consume_local_ai() { if (license_.local_ai_used >= license_.local_ai_limit) return false; ++license_.local_ai_used; if (!save()) { --license_.local_ai_used; return false; } return true; }
bool PrivacyConsent::activate_license(std::string plan, std::string device_id, std::string expires_at, unsigned int local_ai_limit) { if (plan.empty() || device_id.empty() || expires_at.empty() || local_ai_limit == 0) return false; try { if (std::stoll(expires_at) <= 0) return false; } catch (...) { return false; } license_ = {std::move(plan), std::move(device_id), std::move(expires_at), 0, local_ai_limit}; return save(); }
bool PrivacyConsent::license_active(const std::string& device_id, std::string now_epoch) const { if (device_id.empty() || device_id != license_.device_id) return false; try { return std::stoll(now_epoch) < std::stoll(license_.expires_at); } catch (...) { return false; } }
bool PrivacyConsent::clear_local_state() { std::error_code ec; const bool removed = std::filesystem::remove(state_file_, ec); cloud_ = {}; license_ = {}; return !ec && (removed || !std::filesystem::exists(state_file_)); }
}







