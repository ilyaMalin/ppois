#include "airTrafficController.hpp"

airTrafficController::airTrafficController(std::string callsign, int maxSectorLoad)
    : callsign(std::move(callsign)), activeAircraftCount(0), maxSectorLoad(maxSectorLoad) {}

bool airTrafficController::authorizeTakeoff(const runway &targetRunway, const std::string &flightCode)
{
    if (activeAircraftCount >= maxSectorLoad || !targetRunway.supportsAircraftWeight(100))
    {
        return false;
    }

    ++activeAircraftCount;
    return true;
}

bool airTrafficController::authorizeLanding(const runway &targetRunway, const std::string &flightCode)
{
    if (activeAircraftCount >= maxSectorLoad)
    {
        return false;
    }

    ++activeAircraftCount;
    return true;
}

void airTrafficController::releaseSectorSlot()
{
    if (activeAircraftCount > 0)
    {
        --activeAircraftCount;
    }
}
