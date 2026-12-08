#include "securityCheckpoint.hpp"

securityCheckpoint::securityCheckpoint(std::string laneId)
    : laneId(std::move(laneId)), queueLength(0), alertActive(false) {}

int securityCheckpoint::estimatedWaitMinutes(int secondsPerPassenger) const
{
    return (queueLength * secondsPerPassenger) / 60;
}

void securityCheckpoint::triggerAlert(const std::string &detail)
{
    alertActive = true;
    throw securityAlertException("Alert on " + laneId + ": " + detail);
}

void securityCheckpoint::clearAlert()
{
    alertActive = false;
}