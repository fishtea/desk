#include "native_knowledge.h"
#include <cassert>
#include <filesystem>
#include <fstream>
int main(){using namespace aifm;auto root=std::filesystem::temp_directory_path()/"aifm-knowledge";std::filesystem::remove_all(root);std::filesystem::create_directories(root);auto f=root/"a.txt";std::ofstream(f)<<"alpha\nbeta\n";auto k=root/"k.txt";assert(native_knowledge_build("p",{f},k));assert(native_knowledge_ask(k,"beta").find("beta")!=std::string::npos);assert(native_ai_analyze(f,1).find("alpha")!=std::string::npos);std::filesystem::remove_all(root);return 0;}
