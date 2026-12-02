#include "sqlite_journal.h"
#include <sqlite3.h>
#include <utility>

namespace aifm {
SqliteJournal::SqliteJournal(std::string database_path) : database_path_(std::move(database_path)) {}
SqliteJournal::~SqliteJournal() { if (db_) sqlite3_close(static_cast<sqlite3*>(db_)); }
bool SqliteJournal::open() {
    if (db_) return true;
    if (sqlite3_open(database_path_.c_str(), reinterpret_cast<sqlite3**>(&db_)) != SQLITE_OK) return false;
    const char* sql = "CREATE TABLE IF NOT EXISTS operation_journal (id TEXT PRIMARY KEY, plan_id TEXT NOT NULL, status TEXT NOT NULL, created_at TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP);";
    return sqlite3_exec(static_cast<sqlite3*>(db_), sql, nullptr, nullptr, nullptr) == SQLITE_OK;
}
bool SqliteJournal::append(const JournalRecord& record) {
    if (!open()) return false;
    sqlite3_stmt* stmt = nullptr;
    const char* sql = "INSERT OR REPLACE INTO operation_journal(id,plan_id,status) VALUES(?,?,?);";
    if (sqlite3_prepare_v2(static_cast<sqlite3*>(db_), sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, record.id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, record.plan_id.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, record.status.c_str(), -1, SQLITE_TRANSIENT);
    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt); return ok;
}
bool SqliteJournal::mark_undone(const std::string& record_id) {
    if (!open()) return false;
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(static_cast<sqlite3*>(db_), "UPDATE operation_journal SET status='undone' WHERE id=?;", -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_text(stmt, 1, record_id.c_str(), -1, SQLITE_TRANSIENT);
    const bool ok = sqlite3_step(stmt) == SQLITE_DONE;
    sqlite3_finalize(stmt); return ok;
}
}







