#include "SQLiteTraderRepository.h"
#include <stdexcept>

SQLiteTraderRepository::SQLiteTraderRepository(const std::string& dbFile)
    : storage_(createStorage(dbFile)) {
    storage_.on_open = [](sqlite3* db) {
        if (sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr) != SQLITE_OK) {
            throw std::runtime_error("Cannot enable foreign key constraints");
        }
        };
    storage_.sync_schema();
}

int SQLiteTraderRepository::add(const Trader& trader) {
    return storage_.insert(trader);
}

std::optional<Trader> SQLiteTraderRepository::findById(int id) {
    return storage_.get_optional<Trader>(id);
}

std::vector<Trader> SQLiteTraderRepository::findAll() {
    return storage_.get_all<Trader>();
}

bool SQLiteTraderRepository::update(const Trader& trader) {
    auto existing = storage_.get_optional<Trader>(trader.id);
    if (!existing) {
        return false;
    }
    storage_.update(trader);
    return true;
}

bool SQLiteTraderRepository::remove(int id) {
    auto existing = storage_.get_optional<Trader>(id);
    if (!existing) {
        return false;
    }
    storage_.remove<Trader>(id);
    return true;
}