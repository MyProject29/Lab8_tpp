#pragma once
#include <string>

struct Trader {
    int id = 0;
    std::string fullName;
    std::string brokerageFirm;
    std::string status; // наприклад, "active", "suspended"
};