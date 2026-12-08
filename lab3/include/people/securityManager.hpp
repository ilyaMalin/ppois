#ifndef SECURITYMANAGER_HPP

#define SECURITYMANAGER_HPP
#include "exceptions.hpp"
#include <string>
#include <vector>
#include <algorithm>
#include "securityCheckpoint.hpp"

class securityManager
{
private:
    std::string chiefName;
    std::vector<securityCheckpoint> checkpoints;

public:
    explicit securityManager(std::string);
    void addCheckpoint(const securityCheckpoint &);
    bool hasAnyAlert() const;
    int maxWaitMinutes() const;
};

#endif