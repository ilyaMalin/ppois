#ifndef MAINTENANCEHANGAR_HPP
#define MAINTENANCEHANGAR_HPP

#include "exceptions.hpp"
#include <string>
#include "aircraft.hpp"

class maintenanceHangar {
private:
    std::string hangarCode;
    int bayCapacity;
    int occupiedBays;

public:
    maintenanceHangar(std::string hangarCode, int bayCapacity = 4);
    bool admitAircraft(aircraft& targetAircraft);
    void releaseBay();
};

#endif
