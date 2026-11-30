#include <iostream>
#include <filesystem>
#include <sqlite3.h>
#include "Trader.h"
#include "Order.h"
#include "Database.h"
#include "ITraderRepository.h"
#include "SQLiteTraderRepository.h"
#include "TestData.h"

// 1. Демонстрація сирого SQLite C API
void runRawSQLiteDemo() {
    std::cout << "\n=== RAW SQLITE C API DEMO ===\n";
    sqlite3* db = nullptr;
    if (sqlite3_open("trader_raw.db", &db) != SQLITE_OK) {
        std::cerr << "Cannot open raw db\n";
        return;
    }
    const char* sql = "CREATE TABLE IF NOT EXISTS Trader (id INTEGER PRIMARY KEY AUTOINCREMENT, fullName TEXT NOT NULL, brokerageFirm TEXT NOT NULL, status TEXT NOT NULL);";
    char* errMsg = nullptr;
    sqlite3_exec(db, sql, nullptr, nullptr, &errMsg);

    // Підготовлений запит (Prepared Statement)
    const char* insertSql = "INSERT INTO Trader (fullName, brokerageFirm, status) VALUES (?, ?, ?);";
    sqlite3_stmt* stmt = nullptr;
    sqlite3_prepare_v2(db, insertSql, -1, &stmt, nullptr);
    sqlite3_bind_text(stmt, 1, "Raw Trader", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, "Raw Firm", -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 3, "active", -1, SQLITE_TRANSIENT);

    sqlite3_step(stmt);
    int rawId = static_cast<int>(sqlite3_last_insert_rowid(db));
    sqlite3_finalize(stmt);
    std::cout << "Inserted via C API with ID: " << rawId << '\n';
    sqlite3_close(db);
}

// 2. Демонстрація патерна Repository та CRUD
void runRepositoryDemo() {
    std::cout << "\n=== REPOSITORY & CRUD DEMO ===\n";
    SQLiteTraderRepository sqliteRepo("trader_repo.db");
    ITraderRepository& repo = sqliteRepo;

    // CREATE
    Trader newTrader{ 0, "Frank Castle", "Punisher Inv.", "active" };
    int id = repo.add(newTrader);
    std::cout << "Added trader ID: " << id << '\n';

    // READ
    auto found = repo.findById(id);
    if (found) {
        std::cout << "Found: " << found->fullName << " (" << found->brokerageFirm << ")\n";
    }

    // UPDATE
    if (found) {
        found->status = "suspended";
        repo.update(*found);
        std::cout << "Updated status to suspended.\n";
    }

    // DELETE
    repo.remove(id);
    std::cout << "Removed trader ID: " << id << ", Exists: " << std::boolalpha << repo.findById(id).has_value() << '\n';
}

// 3. Демонстрація запитів (фільтрація, сортування, ліміт)
void runQueryDemo() {
    using namespace sqlite_orm;
    auto storage = createStorage("trader_queries.db");

    std::cout << "\n=== ORM QUERIES DEMO ===\n";
    auto activeTraders = storage.get_all<Trader>(where(c(&Trader::status) == "active"));
    std::cout << "Active traders count: " << activeTraders.size() << '\n';

    auto topOrders = storage.get_all<Order>(order_by(&Order::totalValue).desc(), limit(3));
    std::cout << "Top 3 orders by value:\n";
    for (const auto& o : topOrders) {
        std::cout << " - Ticker: " << o.ticker << ", Value: " << o.totalValue << '\n';
    }
}

// 4. Демонстрація агрегацій та JOIN
void runAggregateAndJoinDemo() {
    using namespace sqlite_orm;
    auto storage = createStorage("trader_queries.db");

    std::cout << "\n=== AGGREGATE & JOIN DEMO ===\n";
    std::cout << "Total orders count: " << storage.count<Order>() << '\n';
    auto totalVal = storage.sum(&Order::totalValue);
    std::cout << "Total volume of all orders: " << (totalVal ? *totalVal : 0.0) << '\n';
    std::cout << "Average order value: " << storage.avg(&Order::totalValue) << '\n';

    // INNER JOIN
    auto joinedRecords = storage.select(
        columns(&Trader::fullName, &Order::ticker, &Order::totalValue),
        inner_join<Order>(on(c(&Trader::id) == &Order::traderId)),
        order_by(&Order::totalValue).desc(),
        limit(3)
    );
    std::cout << "Top 3 joined records (Trader + Order):\n";
    for (const auto& [name, ticker, val] : joinedRecords) {
        std::cout << " * " << name << " ordered " << ticker << " for " << val << '\n';
    }
}

// 5. Демонстрація транзакцій COMMIT та ROLLBACK
void runTransactionDemo() {
    auto storage = createStorage("trader_queries.db");
    storage.open_forever();

    std::cout << "\n=== TRANSACTION DEMO (COMMIT) ===\n";
    bool committed = storage.transaction([&]() {
        Trader t{ 0, "New Investor", "WallStreet Ltd", "active" };
        int tId = storage.insert(t);
        Order o{ 0, tId, "NVDA", "BUY", 50000.0 };
        storage.insert(o);
        return true; // COMMIT
        });
    std::cout << "Transaction committed successfully: " << std::boolalpha << committed << '\n';

    std::cout << "\n=== TRANSACTION DEMO (ROLLBACK) ===\n";
    try {
        storage.transaction([&]() {
            Trader t{ 0, "Bad Investor", "Risk Corp", "active" };
            int tId = storage.insert(t);
            // Навмисно передаємо неіснуючий traderId = -1 для порушення зовнішнього ключа
            Order badOrder{ 0, -1, "BTC", "BUY", 100000.0 };
            storage.insert(badOrder);
            return true;
            });
    }
    catch (const std::exception& ex) {
        std::cout << "Caught expected exception: " << ex.what() << '\n';
        std::cout << "Changes successfully rolled back!\n";
    }
}

int main() {
    try {
        runRawSQLiteDemo();
        runRepositoryDemo();

        prepareTestData(); // Готує "trader_queries.db" з 5 трейдерами і 15 заявками
        runQueryDemo();
        runAggregateAndJoinDemo();
        runTransactionDemo();
    }
    catch (const std::exception& ex) {
        std::cerr << "Application error: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}