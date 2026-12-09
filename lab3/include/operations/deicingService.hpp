#ifndef DEICINGSERVICE_HPP
#define DEICINGSERVICE_HPP

#include "exceptions.hpp"
#include <string>
#include "aircraft.hpp"

class deicingService {
private:
    std::string padCode;
    double fluidLiters;

public:
    deicingService(std::string padCode, double fluidLiters);
    bool deiceAircraft(aircraft& targetAircraft, double litersNeeded);
    void refillFluid(double liters);
};

#endif
