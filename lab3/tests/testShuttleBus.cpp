#include <UnitTest++/UnitTest++.h>
#include "shuttleBus.hpp"

TEST(shuttleBusBoarding) {
    shuttleBus sb("BUS-1", 10);
    CHECK_EQUAL(7, sb.boardPassengers(7));
    CHECK_EQUAL(3, sb.boardPassengers(10));
    sb.disembarkAll();
    CHECK_EQUAL(10, sb.boardPassengers(10));
}
