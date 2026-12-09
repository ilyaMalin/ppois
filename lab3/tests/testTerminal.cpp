#include <UnitTest++/UnitTest++.h>
#include "terminal.hpp"

TEST(terminalPassengerFlow) {
    terminal t("T1", 2);
    CHECK(t.admitPassengers(100));
    CHECK(t.occupancyRatio() > 0.0);
    t.releasePassengers(40);
    CHECK_THROW(t.admitPassengers(-5), invalidFlightDataException);
    t.toggleActive(false);
    CHECK_THROW(t.admitPassengers(10), gateUnavailableException);
}
