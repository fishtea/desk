#include "sqlite_index.h"
#include <sqlite3.h>
#include <utility>

namespace aifm {
SqliteIndex::SqliteIndex(std::string database_path) : database_path_(std::move(database_path)) {}
SqliteIndex::~SqliteIndex() { if (db_) sqlite3_close(static_cast<sqlite3*>(db_)); }
bool SqliteIndex::open() {
    if (db_) return true; if (sqlite3_open(database_path_.c_str(), reinterpret_cast<sqlite3**>(&db_)) != SQLITE_OK) return false;
    return sqlite3_exec(static_cast<sqlite3*>(db_), "CREATE TABLE IF NOT EXISTS file_index(path TEXT PRIMARY KEY,size INTEGER NOT NULL,fingerprint TEXT NOT NULL,updated_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP); CREATE INDEX IF NOT EXISTS idx_file_fingerprint ON file_index(fingerprint);", nullptr, nullptr, nullptr) == SQLITE_OK;
}
bool SqliteIndex::upsert(const FileEntry& entry) {
    if (!open()) return false; sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(static_cast<sqlite3*>(db_), "INSERT INTO file_index(path,size,fingerprint) VALUES(?,?,?) ON CONFLICT(path) DO UPDATE SET size=excluded.size,fingerprint=excluded.fingerprint,updated_at=CURRENT_TIMESTAMP;", -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, entry.path.c_str(), -1, SQLITE_TRANSIENT); sqlite3_bind_int64(stmt, 2, static_cast<sqlite3_int64>(entry.size)); sqlite3_bind_text(stmt, 3, entry.fingerprint.c_str(), -1, SQLITE_TRANSIENT); const bool ok = sqlite3_step(stmt) == SQLITE_DONE; sqlite3_finalize(stmt); return ok;
}
bool SqliteIndex::remove(const std::string& path) {
    if (!open()) return false; sqlite3_stmt* stmt = nullptr; if (sqlite3_prepare_v2(static_cast<sqlite3*>(db_), "DELETE FROM file_index WHERE path=?;", -1, &stmt, nullptr) != SQLITE_OK) return false; sqlite3_bind_text(stmt, 1, path.c_str(), -1, SQLITE_TRANSIENT); const bool ok = sqlite3_step(stmt) == SQLITE_DONE; sqlite3_finalize(stmt); return ok;
}
std::vector<FileEntry> SqliteIndex::search(const std::string& query) const {
    std::vector<FileEntry> result; if (!db_) return result; sqlite3_stmt* stmt = nullptr; if (sqlite3_prepare_v2(static_cast<sqlite3*>(db_), "SELECT path,size,fingerprint FROM file_index WHERE path LIKE ? ORDER BY updated_at DESC LIMIT 500;", -1, &stmt, nullptr) != SQLITE_OK) return result; const std::string pattern = "%" + query + "%"; sqlite3_bind_text(stmt, 1, pattern.c_str(), -1, SQLITE_TRANSIENT); while (sqlite3_step(stmt) == SQLITE_ROW) result.push_back({reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0)), static_cast<std::uintmax_t>(sqlite3_column_int64(stmt, 1)), reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2))}); sqlite3_finalize(stmt); return result;
}
std::vector<std::vector<FileEntry>> SqliteIndex::duplicates() const {
    std::vector<std::vector<FileEntry>> result; if (!db_) return result; sqlite3_stmt* groups = nullptr; if (sqlite3_prepare_v2(static_cast<sqlite3*>(db_), "SELECT fingerprint FROM file_index WHERE fingerprint<>'' GROUP BY fingerprint HAVING COUNT(*)>1;", -1, &groups, nullptr) != SQLITE_OK) return result; while (sqlite3_step(groups) == SQLITE_ROW) { const auto* fingerprint = reinterpret_cast<const char*>(sqlite3_column_text(groups, 0)); sqlite3_stmt* rows = nullptr; sqlite3_prepare_v2(static_cast<sqlite3*>(db_), "SELECT path,size,fingerprint FROM file_index WHERE fingerprint=?;", -1, &rows, nullptr); sqlite3_bind_text(rows, 1, fingerprint, -1, SQLITE_TRANSIENT); std::vector<FileEntry> group; while (sqlite3_step(rows) == SQLITE_ROW) group.push_back({reinterpret_cast<const char*>(sqlite3_column_text(rows, 0)), static_cast<std::uintmax_t>(sqlite3_column_int64(rows, 1)), reinterpret_cast<const char*>(sqlite3_column_text(rows, 2))}); sqlite3_finalize(rows); if (group.size() > 1) result.push_back(std::move(group)); } sqlite3_finalize(groups); return result;
}
}







