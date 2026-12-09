#include "airlinePartner.hpp"

airlinePartner::airlinePartner(std::string iataCode, std::string airlineName, double creditBalance)
    : iataCode(std::move(iataCode)), airlineName(std::move(airlineName)), creditBalance(creditBalance) {}

void airlinePartner::payAirportFee(double amount)
{
    if (amount < 0.0)
    {
        throw invalidFlightDataException("Negative fee");
    }
    if (amount > creditBalance)
    {
        throw fuelShortageException("Insufficient balance");
    }

    creditBalance -= amount;
}

void airlinePartner::topUpCredit(double amount)
{
    if (amount > 0.0)
    {
        creditBalance += amount;
    }
}