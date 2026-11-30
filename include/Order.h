#pragma once
#include <string>

struct Order {
    int id = 0;
    int traderId = 0;
    std::string ticker;     // наприклад, "AAPL", "TSLA"
    std::string orderType;  // "BUY" або "SELL"
    double totalValue = 0.0;// числове поле для SUM, AVG
};