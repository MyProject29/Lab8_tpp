#pragma once
#include <string>
#include "sqlite_orm/sqlite_orm.h"
#include "Trader.h"
#include "Order.h"

inline auto createStorage(const std::string& filename) {
    using namespace sqlite_orm;
    return make_storage(
        filename,
        make_table(
            "Trader",
            make_column("id", &Trader::id, primary_key().autoincrement()),
            make_column("fullName", &Trader::fullName, not_null()),
            make_column("brokerageFirm", &Trader::brokerageFirm, not_null()),
            make_column("status", &Trader::status, not_null())
        ),
        make_table(
            "Order",
            make_column("id", &Order::id, primary_key().autoincrement()),
            make_column("traderId", &Order::traderId, not_null()),
            make_column("ticker", &Order::ticker, not_null()),
            make_column("orderType", &Order::orderType, not_null()),
            make_column("totalValue", &Order::totalValue, not_null()),
            foreign_key(&Order::traderId).references(&Trader::id)
        )
    );
}