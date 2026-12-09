#ifndef PARKINGLOT_HPP
#define PARKINGLOT_HPP

#include "exceptions.hpp"
#include <string>

class parkingLot {
private:
    std::string zoneName;
    int totalSpots;
    int occupiedSpots;
    double hourlyRate;

public:
    parkingLot(std::string zoneName, int totalSpots, double hourlyRate = 3.0);
    bool parkVehicle();
    double exitVehicle(int hoursParked);
};

#endif
