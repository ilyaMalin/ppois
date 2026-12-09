#include <UnitTest++/UnitTest++.h>
#include <memory>
#include "airportSystem.hpp"
#include "airport.hpp"
#include "flight.hpp"
#include "airlinePartner.hpp"
#include "plane.hpp"

TEST(airportSystemFacade) {
    airport ap("MSQ", "Minsk", 2);
    airportSystem sys("MainSystem", ap);
    sys.scheduleFlight(flight("B2-900", "MSQ", "LED"));
    sys.delayAndNotifyFlight("B2-900", 10, 80);
    airlinePartner partner("B2", "Belavia", 10000.0);
    CHECK(sys.settlePartnerInvoice(partner, 50, 1) > 0.0);
    auto pl = std::make_shared<plane>();
    CHECK(sys.dockPlane(pl));
}
