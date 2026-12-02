#pragma once
#include "operation_journal.h"
#include <string>

namespace aifm {
class SqliteJournal final : public OperationJournal {
public:
    explicit SqliteJournal(std::string database_path);
    ~SqliteJournal() override;
    bool open();
    bool append(const JournalRecord& record) override;
    bool mark_undone(const std::string& record_id) override;
private:
    std::string database_path_;
    void* db_{nullptr};
};
}






