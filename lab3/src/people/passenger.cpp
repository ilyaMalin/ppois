#include "passenger.hpp"

passenger::passenger(std::string passportNumber, std::string fullName)
    : passportNumber(std::move(passportNumber)), fullName(std::move(fullName)), checkedIn(false), boarded(false) {}

bool passenger::validatePassport() const
{
    return passportNumber.size() >= 6 && !fullName.empty();
}

void passenger::completeCheckIn()
{
    if (!validatePassport())
    {
        throw invalidTicketException("Invalid passport");
    }

    checkedIn = true;
}

void passenger::boardAircraft()
{
    if (!checkedIn)
    {
        throw invalidTicketException("Not checked in");
    }

    boarded = true;
}