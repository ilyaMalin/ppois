#include "baggageClaim.hpp"

baggageClaim::baggageClaim(std::string beltId) : beltId(std::move(beltId)), bagCount(0), running(false) {}

void baggageClaim::startBelt()
{
    running = true;
}

void baggageClaim::stopBelt()
{
    running = false;
}

int baggageClaim::deliverBags(int count)
{
    if (count < 0)
    {
        throw invalidFlightDataException("Negative bags");
    }

    bagCount += count;
    return bagCount;
}
