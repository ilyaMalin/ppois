#include "terminal.hpp"

terminal::terminal(std::string name, int gateCapacity)
    : name(std::move(name)), gateCapacity(gateCapacity), currentPassengers(0), active(true)
{
    if (gateCapacity <= 0)
    {
        throw invalidFlightDataException("Invalid terminal capacity");
    }
}

bool terminal::admitPassengers(int count)
{
    if (!active)
    {
        throw gateUnavailableException("Terminal inactive");
    }
    if (count < 0)
    {
        throw invalidFlightDataException("Negative count");
    }
    if (currentPassengers + count > gateCapacity * 120)
    {
        return false;
    }

    currentPassengers += count;
    return true;
}

void terminal::releasePassengers(int count)
{
    if (count < 0)
    {
        throw invalidFlightDataException("Negative count");
    }

    currentPassengers = std::max(0, currentPassengers - count);
}

double terminal::occupancyRatio() const
{
    return static_cast<double>(currentPassengers) / static_cast<double>(gateCapacity * 120);
}

void terminal::toggleActive(bool state)
{
    active = state;
}