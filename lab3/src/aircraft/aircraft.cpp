#include "aircraft.hpp"

aircraft::aircraft(std::string tailNumber, std::string model, int maxSeats, int maxWeightTons)
    : tailNumber(std::move(tailNumber)), model(std::move(model)), maxSeats(maxSeats),
      maxWeightTons(maxWeightTons), maintenanceRequired(false)
{
    if (this->maxSeats <= 0 || this->maxWeightTons <= 0)
    {
        throw invalidFlightDataException("Invalid aircraft specs");
    }
}

void aircraft::flagMaintenance(const std::string &reason)
{
    maintenanceRequired = true;
}

void aircraft::clearMaintenance()
{
    maintenanceRequired = false;
}

bool aircraft::canFlyRoute(int distanceKm, int payloadTons) const
{
    if (maintenanceRequired)
    {
        return false;
    }

    return payloadTons <= maxWeightTons && distanceKm > 0 && distanceKm <= maxWeightTons * 120;
}