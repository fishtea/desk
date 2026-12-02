#pragma once
#include "operation_journal.h"
#include <filesystem>
#include <string>
#include <vector>

namespace aifm {
struct MoveProposal { std::string from; std::string to; bool selected{true}; };
struct MoveResult { bool ok{false}; std::string error; std::vector<JournalAction> actions; };

class FileEngine {
public:
    std::vector<MoveProposal> preview_by_extension(const std::filesystem::path& root) const;
    MoveResult execute(const std::vector<MoveProposal>& proposals) const;
    bool undo(const std::vector<JournalAction>& actions) const;
private:
    static std::filesystem::path unique_target(const std::filesystem::path& path);
};
}






