#include "flight.hpp"

flight::flight(std::string flightNumber, std::string origin, std::string destination)
    : flightNumber(std::move(flightNumber)), origin(std::move(origin)), destination(std::move(destination)),
      delayMinutes(0), boardingOpen(false), departed(false)
{
    if (this->flightNumber.empty() || this->origin == this->destination)
    {
        throw invalidFlightDataException("Invalid flight");
    }
}

const std::string &flight::getFlightNumber() const
{
    return flightNumber;
}

void flight::addDelay(int minutes)
{
    if (minutes < 0)
    {
        throw invalidFlightDataException("Negative delay");
    }

    delayMinutes += minutes;
}

void flight::openBoarding()
{
    if (departed)
    {
        throw invalidFlightDataException("Already departed");
    }

    boardingOpen = true;
}

void flight::closeBoarding()
{
    boardingOpen = false;
}

bool flight::markDeparted()
{
    if (departed)
    {
        return false;
    }

    boardingOpen = false;
    departed = true;

    return true;
}

int flight::effectiveDuration(int baseMinutes) const
{
    return baseMinutes + delayMinutes;
}