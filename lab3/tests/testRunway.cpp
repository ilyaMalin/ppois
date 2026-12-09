#include <UnitTest++/UnitTest++.h>
#include "runway.hpp"

TEST(runwayReservation) {
    runway rw("13R", 3500);
    CHECK(rw.supportsAircraftWeight(200));
    rw.reserveForOperation();
    CHECK_THROW(rw.reserveForOperation(), runwayOccupiedException);
    rw.freeRunway();
    rw.updateSurfaceCondition(true);
    CHECK_THROW(rw.reserveForOperation(), weatherRestrictionException);
}
