#include <UnitTest++/UnitTest++.h>
#include "fuelDepot.hpp"

TEST(fuelDepotRefuelAndReplenish) {
    fuelDepot fd(500.0, 1.5);
    CHECK_CLOSE(150.0, fd.refuelAircraft(100.0), 0.001);
    fd.replenish(200.0);
    CHECK_CLOSE(900.0, fd.refuelAircraft(600.0), 0.001);
    CHECK_THROW(fd.refuelAircraft(1000.0), fuelShortageException);
}
