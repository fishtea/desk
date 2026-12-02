#pragma once
#include "file_index.h"
#include <string>
#include <vector>

namespace aifm {
class SqliteIndex {
public:
    explicit SqliteIndex(std::string database_path);
    ~SqliteIndex();
    bool open();
    bool upsert(const FileEntry& entry);
    bool remove(const std::string& path);
    std::vector<FileEntry> search(const std::string& query) const;
    std::vector<std::vector<FileEntry>> duplicates() const;
private:
    std::string database_path_;
    void* db_{nullptr};
};
}






