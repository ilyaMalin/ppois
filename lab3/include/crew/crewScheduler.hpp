#ifndef CREWSCHEDULER_HPP
#define CREWSCHEDULER_HPP

#include "exceptions.hpp"
#include <string>
#include <vector>
#include "crewMember.hpp"

class crewScheduler {
private:
    std::string shiftName;
    std::vector<crewMember> crew;

public:
    explicit crewScheduler(std::string shiftName);
    void registerCrew(const crewMember& member);
    int availableCrewCount(int flightHours) const;
};

#endif
