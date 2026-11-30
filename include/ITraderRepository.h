#pragma once
#include <optional>
#include <vector>
#include "Trader.h"

class ITraderRepository {
public:
    virtual ~ITraderRepository() = default;
    virtual int add(const Trader& trader) = 0;
    virtual std::optional<Trader> findById(int id) = 0;
    virtual std::vector<Trader> findAll() = 0;
    virtual bool update(const Trader& trader) = 0;
    virtual bool remove(int id) = 0;
};