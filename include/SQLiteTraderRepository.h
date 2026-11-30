#pragma once
#include <string>
#include "ITraderRepository.h"
#include "Database.h"

class SQLiteTraderRepository : public ITraderRepository {
public:
    explicit SQLiteTraderRepository(const std::string& dbFile);
    int add(const Trader& trader) override;
    std::optional<Trader> findById(int id) override;
    std::vector<Trader> findAll() override;
    bool update(const Trader& trader) override;
    bool remove(int id) override;
private:
    using Storage = decltype(createStorage(""));
    Storage storage_;
};