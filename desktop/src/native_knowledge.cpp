#include "native_knowledge.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>
namespace aifm {
bool native_knowledge_build(const std::string& name,const std::vector<std::filesystem::path>& files,const std::filesystem::path& output){if(name.empty()||files.empty())return false;std::error_code ec;if(!output.parent_path().empty())std::filesystem::create_directories(output.parent_path(),ec);if(ec)return false;const auto temporary=output.string()+".aifm-partial";std::filesystem::remove(temporary,ec);std::ofstream out(temporary);if(!out)return false;out<<"name="<<name<<"\n";for(const auto& f:files){std::ifstream in(f);if(!in)continue;std::ostringstream s;s<<in.rdbuf();out<<"file="<<f.string()<<"\n"<<s.str()<<"\n---\n";}out.close();if(!out){std::filesystem::remove(temporary,ec);return false;}std::filesystem::remove(output,ec);std::filesystem::rename(temporary,output,ec);if(ec){std::filesystem::remove(temporary,ec);return false;}return true;}
std::string native_knowledge_ask(const std::filesystem::path& file,const std::string& question){std::ifstream in(file);if(!in||question.empty())return {};std::string needle=question;std::transform(needle.begin(),needle.end(),needle.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});std::string line,out,source;while(std::getline(in,line)){if(line.rfind("file=",0)==0){source=line.substr(5);continue;}auto lowered=line;std::transform(lowered.begin(),lowered.end(),lowered.begin(),[](unsigned char c){return static_cast<char>(std::tolower(c));});if(lowered.find(needle)!=std::string::npos)out+="[source="+source+"] "+line+"\n";}return out;}
std::string native_ai_analyze(const std::filesystem::path& file,unsigned sentences){std::ifstream in(file);if(!in)return {};std::string line,out;unsigned count=0;while(std::getline(in,line)&&count<sentences){if(!line.empty()){out+=line+"\n";++count;}}return out;}
}
