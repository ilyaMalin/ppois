#include "dutyFreeShop.hpp"
#include <algorithm>
#include <utility>

dutyFreeShop::dutyFreeShop(std::string shopName)
    : shopName(std::move(shopName)), dailyRevenue(0.0), itemsSold(0) {}

double dutyFreeShop::registerSale(double amount, bool taxFreeEligible) {
    if (amount <= 0.0) throw invalidFlightDataException("Sale amount must be positive");
    double finalPrice = taxFreeEligible ? amount * 0.85 : amount;
    dailyRevenue += finalPrice;
    ++itemsSold;
    return finalPrice;
}

double dutyFreeShop::averageReceipt() const {
    return itemsSold == 0 ? 0.0 : dailyRevenue / itemsSold;
}
