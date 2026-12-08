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
    for (int seat : seats)
    {
        passengerCabin.setSeat(seat);
    }
}

void passengerPlane::vacateSeat(const std::set<int> &seats)
{
    for (int seat : seats)
    {
        passengerCabin.vacateSeat(seat);
    }
}