#ifndef AIRCRAFT_HPP

#define AIRCRAFT_HPP
#include "exceptions.hpp"
#include <string>
#include <algorithm>
#include <utility>

class aircraft
{
private:
    std::string tailNumber;
    std::string model;
    int maxSeats;
    int maxWeightTons;
    bool maintenanceRequired;

public:
    aircraft(std::string, std::string, int, int);
    void flagMaintenance(const std::string &);
    void clearMaintenance();
    bool canFlyRoute(int, int) const;
};

#endif