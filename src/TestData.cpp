#include "TestData.h"
#include "Database.h"
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <vector>

void prepareTestData() {
    const std::string dbFile = "trader_queries.db";
    std::filesystem::remove(dbFile);
    auto storage = createStorage(dbFile);

    storage.on_open = [](sqlite3* db) {
        if (sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr) != SQLITE_OK) {
            throw std::runtime_error("Cannot enable foreign keys");
        }
        };
    storage.open_forever();
    storage.sync_schema();

    std::vector<Trader> traders = {
        {0, "Alice Smith", "Alpha Brokerage", "active"},
        {0, "Bob Johnson", "Beta Capital", "active"},
        {0, "Charlie Brown", "Gamma Invest", "suspended"},
        {0, "Diana Prince", "Delta Trade", "active"},
        {0, "Ethan Hunt", "Omega Financial", "active"}
    };

    std::vector<int> traderIds;
    for (const auto& t : traders) {
        traderIds.push_back(storage.insert(t));
    }

    std::vector<Order> orders = {
        {0, traderIds[0], "AAPL", "BUY", 12500.0},
        {0, traderIds[0], "TSLA", "SELL", 8400.0},
        {0, traderIds[0], "MSFT", "BUY", 15200.0},
        {0, traderIds[1], "GOOGL", "BUY", 24000.0},
        {0, traderIds[1], "AMZN", "SELL", 9100.0},
        {0, traderIds[1], "META", "BUY", 11500.0},
        {0, traderIds[2], "NFLX", "SELL", 3200.0},
        {0, traderIds[2], "AMD", "BUY", 4500.0},
        {0, traderIds[2], "NVDA", "BUY", 18900.0},
        {0, traderIds[3], "INTC", "SELL", 2100.0},
        {0, traderIds[3], "IBM", "BUY", 6700.0},
        {0, traderIds[3], "ORCL", "BUY", 7800.0},
        {0, traderIds[4], "TSLA", "BUY", 29000.0},
        {0, traderIds[4], "AAPL", "SELL", 14300.0},
        {0, traderIds[4], "GOOGL", "SELL", 21000.0}
    };

    for (const auto& o : orders) {
        storage.insert(o);
    }

    std::cout << "Test database prepared successfully.\n";
    std::cout << "Traders count: " << storage.count<Trader>() << '\n';
    std::cout << "Orders count: " << storage.count<Order>() << '\n';
}