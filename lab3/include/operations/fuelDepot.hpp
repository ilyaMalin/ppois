#ifndef FUELDEPOT_HPP
#define FUELDEPOT_HPP

#include "exceptions.hpp"

class fuelDepot {
private:
    double availableLiters;
    double pricePerLiter;

public:
    fuelDepot(double availableLiters, double pricePerLiter = 1.2);
    double refuelAircraft(double requestedLiters);
    void replenish(double addedLiters);
};

#endif
