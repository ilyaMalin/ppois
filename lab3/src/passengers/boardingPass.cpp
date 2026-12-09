#include "boardingPass.hpp"

boardingPass::boardingPass(std::string passId, std::string gateId, std::string seatNumber)
    : passId(std::move(passId)), gateId(std::move(gateId)), seatNumber(std::move(seatNumber)), scanned(false) {}

bool boardingPass::scanAtGate()
{
    if (scanned)
    {
        return false;
    }

    scanned = true;
    return true;
}

bool boardingPass::matchesGate(const std::string &currentGateId) const
{
    return gateId == currentGateId;
}