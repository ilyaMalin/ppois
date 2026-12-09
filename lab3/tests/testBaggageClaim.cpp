#include <UnitTest++/UnitTest++.h>
#include "baggageClaim.hpp"

TEST(baggageClaimBelt) {
    baggageClaim bc("BELT-1");
    bc.startBelt();
    CHECK_EQUAL(12, bc.deliverBags(12));
    bc.stopBelt();
    CHECK_THROW(bc.deliverBags(-1), invalidFlightDataException);
}
