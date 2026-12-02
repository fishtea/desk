#include "native_search.h"
#include <cassert>
#include <filesystem>
#include <fstream>
int main(){using namespace aifm;auto root=std::filesystem::temp_directory_path()/"aifm-search";std::filesystem::remove_all(root);std::filesystem::create_directories(root);std::ofstream(root/"A.TXT")<<"Alpha Beta";auto idx=root.parent_path()/"aifm-search-index.tsv";assert(native_search_build({root},idx));assert(native_search_query(idx,"beta").find("A.TXT")!=std::string::npos);auto inside=root/"i.tsv";assert(!native_search_build({root},inside));std::filesystem::remove(idx);std::filesystem::remove_all(root);return 0;}
