#include <UnitTest++/UnitTest++.h>
#include "aircraft.hpp"
#include "exceptions.hpp"

SUITE(AircraftTests)
{
    TEST(CanFlyRouteChecksDistancePayloadAndMaintenance)
    {
        aircraft ac("EW-450PO", "Embraer 195", 108, 50);
        CHECK(ac.canFlyRoute(1200, 20));
        CHECK(!ac.canFlyRoute(10000, 20));
        CHECK(!ac.canFlyRoute(1200, 80));

        ac.flagMaintenance("Hydraulic leak");
        CHECK(!ac.canFlyRoute(500, 10));

        ac.clearMaintenance();
        CHECK(ac.canFlyRoute(500, 10));
    }

    TEST(InvalidSpecsThrowException)
    {
        CHECK_THROW(aircraft("", "B737", 0, -5), invalidFlightDataException);
    }
}