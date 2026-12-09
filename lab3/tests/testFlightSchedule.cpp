#include <UnitTest++/UnitTest++.h>
#include "flightSchedule.hpp"

TEST(flightScheduleWeeklyTotal) {
    flightSchedule fs("WINTER-26");
    fs.setRouteFrequency("MSQ-LED", 7);
    fs.setRouteFrequency("MSQ-IST", 4);
    CHECK_EQUAL(11, fs.totalWeeklyFlights());
    CHECK_THROW(fs.setRouteFrequency("MSQ-FRA", -1), invalidFlightDataException);
}
