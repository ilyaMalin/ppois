#include "passengerPlane.hpp"

passengerPlane::passengerPlane(const std::string &name)
{
    this->setName(name);
}

unsigned int passengerPlane::getAmountSeat() const
{
    return this->cabin.getAmoutSeat();
}

void passengerPlane::setSeat(const std::set<int> &seat)
{
    for (auto &it : seat)
    {
        this->cabin.setSeat(it);
    }
}

void passengerPlane::vacateSeat(const std::set<int> &seat)
{
    for (auto &it : seat)
    {
        this->cabin.vacateSeat(it);
    }
}