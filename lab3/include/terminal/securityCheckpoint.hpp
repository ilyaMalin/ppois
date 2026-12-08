#ifndef SECURITYCHECKPOINT_HPP
#define SECURITYCHECKPOINT_HPP

#include "exceptions.hpp"
#include <string>

class securityCheckpoint
{
private:
    std::string laneId;
    int queueLength;
    bool alertActive;

public:
    explicit securityCheckpoint(std::string);
    int estimatedWaitMinutes(int = 45) const;
    void triggerAlert(const std::string &);
    void clearAlert();
};

#endif