#include "crewScheduler.hpp"
crewScheduler::crewScheduler(std::string shiftName) : shiftName(std::move(shiftName)) {}
void crewScheduler::registerCrew(const crewMember& member) { crew.push_back(member); }
int crewScheduler::availableCrewCount(int flightHours) const {
    int count = 0;
    for (const auto& m : crew) { if (m.canTakeFlight(flightHours)) ++count; }
    return count;
}
