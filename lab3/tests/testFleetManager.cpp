#include <UnitTest++/UnitTest++.h>
#include "aircraft.hpp"
#include "exceptions.hpp"
#include "fleetManager.hpp"
#include "maintenanceHangar.hpp"

SUITE(FleetManagerTests)
{
    TEST(ReadyCountAndSendToMaintenance)
    {
        maintenanceHangar hangar("MRO-1", 3);
        fleetManager fleet("MainFleet", hangar);

        fleet.addAircraft(aircraft("EW-450PO", "Embraer 195", 108, 50));
        fleet.addAircraft(aircraft("EW-451PO", "Embraer 195", 108, 50));
        CHECK_EQUAL(2, fleet.readyAircraftCount(1000, 15));

        fleet.sendToMaintenance(0, "Avionics check");
        CHECK_EQUAL(1, fleet.readyAircraftCount(1000, 15));
    }

    TEST(SendToMaintenanceThrowsOnOutOfRangeIndex)
    {
        maintenanceHangar hangar("MRO-1", 2);
        fleetManager fleet("MainFleet", hangar);
        CHECK_THROW(fleet.sendToMaintenance(10, "Invalid index"), invalidFlightDataException);
    }
}