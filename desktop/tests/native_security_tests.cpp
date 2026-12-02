#include "native_security.h"
#include <cassert>
#include <filesystem>
#include <fstream>
int main(){using namespace aifm; auto p=std::filesystem::temp_directory_path()/"aifm-risk.pdf"; std::ofstream(p) << "%PDF /JavaScript"; auto r=native_security_scan(p); assert(r.ok && r.risk=="suspicious"); std::filesystem::remove(p); auto q=std::filesystem::temp_directory_path()/"aifm-pii.txt"; std::ofstream(q) << "contact test@example.com 13812345678"; auto s=native_security_scan(q); assert(s.ok && s.risk=="suspicious" && s.reasons.size()>=2); std::filesystem::remove(q); return 0;}
