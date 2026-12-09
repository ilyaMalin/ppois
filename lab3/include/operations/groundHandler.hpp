#ifndef GROUNDHANDLER_HPP
#define GROUNDHANDLER_HPP

#include "exceptions.hpp"
#include <string>
#include "fuelDepot.hpp"
#include "baggageClaim.hpp"

class groundHandler {
private:
    std::string teamCode;
    fuelDepot depot;

public:
    groundHandler(std::string teamCode, fuelDepot depot);
    double serviceFlight(double fuelLiters, baggageClaim& claim, int bags);
};

#endif
