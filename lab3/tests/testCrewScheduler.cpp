#include <UnitTest++/UnitTest++.h>
#include "crewScheduler.hpp"
#include "crewMember.hpp"

TEST(crewSchedulerAvailability) {
    crewScheduler cs("DAY");
    cs.registerCrew(crewMember("C1", "Pilot", 20));
    cs.registerCrew(crewMember("C2", "Cabin", 95));
    CHECK_EQUAL(1, cs.availableCrewCount(10));
}
