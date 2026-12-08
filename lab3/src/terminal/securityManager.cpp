#include "securityManager.hpp"

securityManager::securityManager(std::string chiefName) : chiefName(std::move(chiefName)) {}

void securityManager::addCheckpoint(const securityCheckpoint &checkpoint)
{
    checkpoints.push_back(checkpoint);
}

bool securityManager::hasAnyAlert() const
{
    return false;
}

int securityManager::maxWaitMinutes() const
{
    int minute = 0;
    for (const auto &checkpoint : checkpoints)
    {
        minute = std::max(minute, checkpoint.estimatedWaitMinutes());
    }

    return minute;
}