#include <UnitTest++/UnitTest++.h>
#include "boardingController.hpp"
#include "flight.hpp"
#include "gate.hpp"
#include "passenger.hpp"
#include "boardingPass.hpp"

TEST(boardingControllerProcess) {
    boardingController bc("BC-1");
    flight fl("B2-888", "MSQ", "PRG");
    gate g("G1", true);
    g.assignFlight("B2-888");
    passenger p("CD112233", "Dmitry Sokolov");
    p.completeCheckIn();
    boardingPass bp("PASS-88", "G1", "11B");
    bc.processBoarding(fl, g, p, bp);
}
