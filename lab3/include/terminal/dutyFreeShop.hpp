#ifndef DUTYFREESHOP_HPP
#define DUTYFREESHOP_HPP

#include "exceptions.hpp"
#include <string>

class dutyFreeShop {
private:
    std::string shopName;
    double dailyRevenue;
    int itemsSold;

public:
    explicit dutyFreeShop(std::string shopName);
    double registerSale(double amount, bool taxFreeEligible);
    double averageReceipt() const;
};

#endif
