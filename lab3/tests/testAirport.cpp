#include <UnitTest++/UnitTest++.h>
#include "airport.hpp"

TEST(airportOperations) {
    airport ap("MSQ", "Minsk", 2);
    CHECK(ap.canOperateFlight(4.5));
    CHECK_EQUAL(60, ap.estimateDailyCapacity(30));
    ap.closeAirport("Fog");
    CHECK_THROW(ap.canOperateFlight(5.0), weatherRestrictionException);
    ap.reopenAirport();
    CHECK(ap.canOperateFlight(5.0));
}
