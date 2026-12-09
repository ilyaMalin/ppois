#include "fleetManager.hpp"
#include <algorithm>
#include <utility>

fleetManager::fleetManager(std::string departmentName, maintenanceHangar hangar)
    : departmentName(std::move(departmentName)), hangar(std::move(hangar)) {}

void fleetManager::addAircraft(const aircraft& item) {
    fleet.push_back(item);
}

int fleetManager::readyAircraftCount(int distanceKm, int payloadTons) const {
    int ready = 0;
    for (const auto& ac : fleet) {
        if (ac.canFlyRoute(distanceKm, payloadTons)) ++ready;
    }
    return ready;
}

void fleetManager::sendToMaintenance(size_t index, const std::string& reason) {
    if (index >= fleet.size()) throw invalidFlightDataException("Aircraft index out of range");
    fleet[index].flagMaintenance(reason);
    hangar.admitAircraft(fleet[index]);
}
