#pragma once
#include <string>
#include <vector>

namespace aifm {
struct JournalAction { std::string kind; std::string from; std::string to; };
struct JournalRecord { std::string id; std::string plan_id; std::string status; std::vector<JournalAction> actions; };

// 正式版写入层的稳定接口；实现将接入 SQLite + 原子事务。
class OperationJournal {
public:
    virtual ~OperationJournal() = default;
    virtual bool append(const JournalRecord& record) = 0;
    virtual bool mark_undone(const std::string& record_id) = 0;
};
}






