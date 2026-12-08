#include <UnitTest++/UnitTest++.h>
#include "flight.hpp"

TEST(flightStatusAndDelay) {
    flight fl("B2-303", "MSQ", "WAW");
    CHECK_EQUAL("B2-303", fl.getFlightNumber());
    fl.addDelay(15);
    CHECK_EQUAL(95, fl.effectiveDuration(80));
    fl.openBoarding();
    fl.closeBoarding();
    CHECK(fl.markDeparted());
    CHECK(!fl.markDeparted());
    CHECK_THROW(fl.addDelay(-1), invalidFlightDataException);
}
