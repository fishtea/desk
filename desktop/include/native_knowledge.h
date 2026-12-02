#pragma once
#include <filesystem>
#include <string>
#include <vector>
namespace aifm { bool native_knowledge_build(const std::string& name,const std::vector<std::filesystem::path>& files,const std::filesystem::path& output); std::string native_knowledge_ask(const std::filesystem::path& file,const std::string& question); std::string native_ai_analyze(const std::filesystem::path& file,unsigned sentences); }
