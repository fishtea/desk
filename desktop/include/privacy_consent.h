#pragma once
#include <string>

namespace aifm {
struct CloudConsent { bool enabled{false}; std::string purpose; std::string data_scope; std::string granted_at; };
struct LicenseState { std::string plan{"free"}; std::string device_id; std::string expires_at; unsigned int local_ai_used{0}; unsigned int local_ai_limit{20}; };
class PrivacyConsent {
public:
    explicit PrivacyConsent(std::string state_file);
    bool load();
    bool save() const;
    bool grant_cloud(std::string purpose, std::string data_scope);
    void revoke_cloud();
    const CloudConsent& cloud() const noexcept { return cloud_; }
    const LicenseState& license() const noexcept { return license_; }
    bool consume_local_ai();
    bool activate_license(std::string plan, std::string device_id, std::string expires_at, unsigned int local_ai_limit);
    bool license_active(const std::string& device_id, std::string now_epoch) const;
    bool clear_local_state();
private:
    std::string state_file_;
    CloudConsent cloud_;
    LicenseState license_;
};
}






