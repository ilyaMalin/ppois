#include <UnitTest++/UnitTest++.h>
#include "cockpit.hpp"

TEST(cockpitPilotSeats) {
    cockpit cp;
    CHECK(!cp.isPilotSeatOccupied(0));
    CHECK(!cp.isPilotSeatOccupied(1));
    cp.setCockpitSeat(0, true);
    CHECK(cp.isPilotSeatOccupied(0));
    CHECK_THROW(cp.setCockpitSeat(5, true), invalidFlightDataException);
    CHECK_THROW(cp.isPilotSeatOccupied(-1), invalidFlightDataException);
}
