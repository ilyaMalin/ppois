#include "cockpit.hpp"

void cockpit::setCockpitSeat(int place, bool taken)
{
    if (place == 0)
    {
        seat.first = taken;
    }
    else if (place == 1)
    {
        seat.second = taken;
    }
    else
    {
        throw invalidFlightDataException("Invalid cockpit seat index");
    }
}

bool cockpit::isPilotSeatOccupied(int place) const
{
    if (place == 0)
    {
        return seat.first;
    }
    if (place == 1)
    {
        return seat.second;
    }

    throw invalidFlightDataException("Invalid cockpit seat index");
}