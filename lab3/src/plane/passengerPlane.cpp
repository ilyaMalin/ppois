#include "passengerPlane.hpp"

passengerPlane::passengerPlane(const std::string &planeName)
{
    setName(planeName);
}

unsigned int passengerPlane::getAmountSeat() const
{
    return passengerCabin.getAmountSeat();
}

void passengerPlane::setSeat(const std::set<int> &seats)
{
    for (int s : seats)
        passengerCabin.setSeat(s);
}

void passengerPlane::vacateSeat(const std::set<int> &seats)
{
    for (int s : seats)
        passengerCabin.vacateSeat(s);
}