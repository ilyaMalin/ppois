#include <UnitTest++/UnitTest++.h>
#include "groundHandler.hpp"
#include "fuelDepot.hpp"
#include "baggageClaim.hpp"

TEST(groundHandlerService) {
    fuelDepot fd(2000.0, 1.0);
    baggageClaim bc("BELT-5");
    groundHandler gh("GH-A", fd);
    double cost = gh.serviceFlight(250.0, bc, 40);
    CHECK_CLOSE(250.0, cost, 0.001);
}
