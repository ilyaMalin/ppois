#include "parkingLot.hpp"
#include <algorithm>
parkingLot::parkingLot(std::string zoneName, int totalSpots, double hourlyRate)
    : zoneName(std::move(zoneName)), totalSpots(totalSpots), occupiedSpots(0), hourlyRate(hourlyRate) {}
bool parkingLot::parkVehicle() {
    if (occupiedSpots >= totalSpots) return false;
    ++occupiedSpots;
    return true;
}
double parkingLot::exitVehicle(int hoursParked) {
    if (occupiedSpots > 0) --occupiedSpots;
    return std::max(0, hoursParked) * hourlyRate;
}
