#include "hangar.hpp"

hangar::hangar(unsigned maxAmountPlane) : maxAmountPlane(maxAmountPlane)
{
    this->_hangar.reserve(maxAmountPlane);
}

bool hangar::appendPlane(std::shared_ptr<plane> plane)
{
    if (this->_hangar.size() < this->maxAmountPlane)
    {
        this->_hangar.push_back(plane);
        return true;
    }

    return false;
}

bool hangar::erasePlane(unsigned int planeId)
{
    for (auto plane = this->_hangar.begin(); plane != this->_hangar.end(); plane++)
    {
        if ((*plane)->getId() == planeId)
        {
            this->_hangar.erase(plane);
            return true;
        }
    }
    return false;
}

void hangar::setMaxAmountPlane(unsigned maxAmount)
{
    this->maxAmountPlane = maxAmount;
    this->_hangar.reserve(maxAmount);
}

void hangar::repairPlane(unsigned int planeId)
{
    for (const auto &plane : this->_hangar)
    {
        if (plane->getId() == planeId)
        {
            plane->setStatusState(STATUSPLANESTATE::ALLGOOD);
            break;
        }
    }
}