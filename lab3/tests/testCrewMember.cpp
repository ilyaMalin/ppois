#include <UnitTest++/UnitTest++.h>
#include "crewMember.hpp"

TEST(crewMemberHours) {
    crewMember cm("EMP-1", "Navigator", 80);
    CHECK(cm.canTakeFlight(15, 100));
    CHECK(!cm.canTakeFlight(25, 100));
    cm.logFlightHours(10);
    CHECK(!cm.canTakeFlight(15, 100));
    cm.setAvailability(false);
    CHECK(!cm.canTakeFlight(1, 100));
}
