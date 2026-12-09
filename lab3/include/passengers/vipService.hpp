#ifndef VIPSERVICE_HPP
#define VIPSERVICE_HPP

#include "exceptions.hpp"
#include <string>
#include "shuttleBus.hpp"
#include "passenger.hpp"

class vipService {
private:
    std::string serviceTier;
    shuttleBus escortVehicle;
    int vipServedCount{0};

public:
    vipService(std::string serviceTier, shuttleBus escortVehicle);
    bool escortVipPassenger(passenger& targetPassenger, bool hasVipAccess);
};

#endif
