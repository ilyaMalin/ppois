#include <UnitTest++/UnitTest++.h>
#include "parkingLot.hpp"

TEST(parkingLotParkAndExit) {
    parkingLot pl("P1", 1, 5.0);
    CHECK(pl.parkVehicle());
    CHECK(!pl.parkVehicle());
    CHECK_CLOSE(15.0, pl.exitVehicle(3), 0.001);
    CHECK(pl.parkVehicle());
}
