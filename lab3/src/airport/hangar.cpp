#include "hangar.hpp"

hangar::hangar(unsigned int maxAmount) : maxAmountPlane(maxAmount)
{
    planeStorage.reserve(maxAmount);
}

bool hangar::appendPlane(const std::shared_ptr<plane> &targetPlane)
{
    if (!targetPlane)
    {
        throw invalidFlightDataException("Null plane pointer");
    }
    if (planeStorage.size() < maxAmountPlane)
    {
        planeStorage.push_back(targetPlane);
        return true;
    }
    return false;
}

bool hangar::erasePlane(unsigned int planeId)
{
    for (auto it = planeStorage.begin(); it != planeStorage.end(); ++it)
    {
        if ((*it)->getId() == planeId)
        {
            planeStorage.erase(it);
            return true;
        }
    }
    return false;
}

void hangar::setMaxAmountPlane(unsigned int maxAmount)
{
    maxAmountPlane = maxAmount;
    planeStorage.reserve(maxAmount);
}

void hangar::repairPlane(unsigned int planeId)
{
    for (const auto &p : planeStorage)
    {
        if (p->getId() == planeId)
        {
            p->setStatusState(0);
            break;
        }
    }
}