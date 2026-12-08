#include <UnitTest++/UnitTest++.h>
#include "plane.hpp"

TEST(planeLifecycleAndStatus) {
    plane p;
    CHECK(p.getId() > 0);
    CHECK_EQUAL(0, p.getStatusInSky());
    CHECK_EQUAL(0, p.getStatusState());
    p.setName("IL-96");
    p.seat();
    p.sendMessage();
    p.fly();
    CHECK_EQUAL(1, p.getStatusInSky());
    CHECK_THROW(p.setName(""), invalidFlightDataException);
    p.setStatusState(1);
    CHECK_THROW(p.fly(), aircraftMaintenanceException);
}
