#ifndef FLEETMANAGER_HPP
#define FLEETMANAGER_HPP

#include "exceptions.hpp"
#include <string>
#include <vector>
#include "aircraft.hpp"
#include "maintenanceHangar.hpp"

class fleetManager {
private:
    std::string departmentName;
    std::vector<aircraft> fleet;
    maintenanceHangar hangar;

public:
    fleetManager(std::string departmentName, maintenanceHangar hangar);
    void addAircraft(const aircraft& item);
    int readyAircraftCount(int distanceKm, int payloadTons) const;
    void sendToMaintenance(size_t index, const std::string& reason);
};

#endif
