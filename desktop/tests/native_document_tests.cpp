#include "native_document.h"
#include <cassert>
#include <filesystem>
#include <fstream>
int main(){using namespace aifm; auto root=std::filesystem::temp_directory_path()/"aifm-csv"; std::filesystem::remove_all(root); std::filesystem::create_directories(root); std::ofstream(root/"a.csv")<<"a,b\n1,2\n"; assert(native_extract_csv(root/"a.csv",root/"out.tsv")); std::ifstream in(root/"out.tsv"); std::string s((std::istreambuf_iterator<char>(in)),{}); assert(s.find("a\tb")!=std::string::npos); std::filesystem::remove_all(root); return 0;}
