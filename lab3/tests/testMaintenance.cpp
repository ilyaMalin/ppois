#include <UnitTest++/UnitTest++.h>
#include "aircraft.hpp"
#include "exceptions.hpp"
#include "maintenanceHangar.hpp"
#include "maintenanceRecord.hpp"

SUITE(MaintenanceTests)
{
    TEST(MaintenanceRecordSignOff)
    {
        maintenanceRecord record("EW-450PO", "Landing gear check");
        CHECK(record.requiresFollowUp());
        record.signOff(false);
        CHECK(record.requiresFollowUp());
        record.signOff(true);
        CHECK(!record.requiresFollowUp());
    }

    TEST(MaintenanceHangarAdmitAndReleaseBay)
    {
        aircraft ac("EW-450PO", "Embraer 195", 108, 50);
        maintenanceHangar hangar("MRO-MAIN", 1);

        CHECK(hangar.admitAircraft(ac));
        CHECK(!ac.canFlyRoute(500, 10));
        CHECK(!hangar.admitAircraft(ac));

        hangar.releaseBay();
        CHECK(hangar.admitAircraft(ac));
    }

    TEST(MaintenanceHangarThrowsOnNonPositiveCapacity)
    {
        CHECK_THROW(maintenanceHangar("BAD", 0), invalidFlightDataException);
    }
}