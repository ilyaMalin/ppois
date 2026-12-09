#include <UnitTest++/UnitTest++.h>
#include "gate.hpp"

TEST(gateAssignment) {
    gate g("A1", true);
    CHECK(!g.isReadyForBoarding());
    g.assignFlight("B2-501");
    CHECK(g.isReadyForBoarding());
    CHECK_THROW(g.assignFlight("B2-502"), gateUnavailableException);
    g.releaseGate();
    CHECK(!g.isReadyForBoarding());
}
