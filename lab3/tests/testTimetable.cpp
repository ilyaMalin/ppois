#include <UnitTest++/UnitTest++.h>
#include "timetable.hpp"
#include "flight.hpp"

TEST(timetableSearchAndDelays) {
    timetable tt("2026-12-08");
    flight f1("B2-401", "MSQ", "LED");
    flight f2("B2-402", "MSQ", "SVO");
    f2.addDelay(30);
    tt.addFlight(f1);
    tt.addFlight(f2);
    CHECK_EQUAL(1, tt.countDelayedFlights());
    CHECK_EQUAL("B2-401", tt.findFlight("B2-401").getFlightNumber());
    CHECK_THROW(tt.findFlight("NOPE"), flightNotFoundException);
}
