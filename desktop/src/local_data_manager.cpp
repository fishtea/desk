#include "local_data_manager.h"
#include <utility>
namespace aifm {
bool LocalDataManager::clear_all() { std::error_code ec; if (!std::filesystem::exists(data_root_)) return true; std::filesystem::remove_all(data_root_, ec); return !ec; }
}







