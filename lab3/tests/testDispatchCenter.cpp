#include <UnitTest++/UnitTest++.h>
#include "dispatchCenter.hpp"
#include "airport.hpp"
#include "weatherReport.hpp"
#include "flight.hpp"
#include "runway.hpp"

TEST(dispatchCenterClearance) {
    airport ap("MSQ", "Minsk", 2);
    weatherReport wr(8.0, 5, false);
    dispatchCenter dc("DC-MAIN", ap, wr);
    flight fl("B2-555", "MSQ", "BER");
    runway rw("31", 3600);
    CHECK(dc.clearFlightForDeparture(fl, rw));
    dc.refreshWeather(0.1, 50, true);
    CHECK_THROW(dc.clearFlightForDeparture(fl, rw), weatherRestrictionException);
}
