#include "native_quarantine.h"
#include <cassert>
#include <filesystem>
#include <fstream>
int main(){using namespace aifm; auto root=std::filesystem::temp_directory_path()/"aifm-quarantine"; std::filesystem::remove_all(root); std::filesystem::create_directories(root); auto in=root/"bad.bin"; std::ofstream(in)<<"x"; std::filesystem::path out; assert(native_quarantine_move(in,root/"q",out)); assert(std::filesystem::exists(out)&&!std::filesystem::exists(in)); std::filesystem::remove_all(root); return 0;}
