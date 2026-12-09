#ifndef AIRTRAFFICCONTROLLER_HPP

#define AIRTRAFFICCONTROLLER_HPP
#include "exceptions.hpp"
#include <string>
#include "runway.hpp"

class airTrafficController
{
private:
    std::string callsign;
    int activeAircraftCount;
    int maxSectorLoad;

public:
    airTrafficController(std::string, int = 12);
    bool authorizeTakeoff(const runway &, const std::string &);
    bool authorizeLanding(const runway &, const std::string &);
    void releaseSectorSlot();
};

#endif