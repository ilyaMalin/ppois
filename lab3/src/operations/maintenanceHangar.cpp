#include "maintenanceHangar.hpp"
#include <algorithm>
#include <utility>

maintenanceHangar::maintenanceHangar(std::string hangarCode, int bayCapacity)
    : hangarCode(std::move(hangarCode)), bayCapacity(bayCapacity), occupiedBays(0) {
    if (bayCapacity <= 0) throw invalidFlightDataException("Bay capacity must be positive");
}

bool maintenanceHangar::admitAircraft(aircraft& targetAircraft) {
    if (occupiedBays >= bayCapacity) return false;
    ++occupiedBays;
    targetAircraft.flagMaintenance("In hangar " + hangarCode);
    return true;
}

void maintenanceHangar::releaseBay() {
    if (occupiedBays > 0) --occupiedBays;
}
