#include "runway.hpp"

runway::runway(std::string code, int lengthMeters)
    : code(std::move(code)), lengthMeters(lengthMeters), occupied(false), icy(false)
{
    if (lengthMeters < 1000)
    {
        throw invalidFlightDataException("Runway too short");
    }
}

bool runway::supportsAircraftWeight(int weightTons) const
{
    return weightTons <= (lengthMeters / 10);
}

void runway::reserveForOperation()
{
    if (occupied)
    {
        throw runwayOccupiedException("Runway occupied");
    }
    if (icy)
    {
        throw weatherRestrictionException("Runway icy");
    }

    occupied = true;
}

void runway::freeRunway()
{
    occupied = false;
}

void runway::updateSurfaceCondition(bool isIcy)
{
    icy = isIcy;
}