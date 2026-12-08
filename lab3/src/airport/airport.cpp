#include "airport.hpp"

airport::airport(std::string code, std::string city, int terminalCount)
    : code(std::move(code)), city(std::move(city)), terminalCount(terminalCount), operational(true)
{
    if (this->code.empty() || terminalCount <= 0)
    {
        throw invalidFlightDataException("Invalid airport config");
    }
}

bool airport::canOperateFlight(double visibilityKm) const
{
    if (!operational)
    {
        throw weatherRestrictionException("Airport is closed");
    }

    return visibilityKm >= 0.8;
}

int airport::estimateDailyCapacity(int slotsPerTerminal) const
{
    if (slotsPerTerminal <= 0)
    {
        throw invalidFlightDataException("Invalid slot count");
    }

    return operational ? terminalCount * slotsPerTerminal : 0;
}

void airport::closeAirport(const std::string &reason)
{
    operational = false;
}

void airport::reopenAirport()
{
    operational = true;
}