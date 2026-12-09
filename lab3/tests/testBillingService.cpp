#include <UnitTest++/UnitTest++.h>
#include "billingService.hpp"
#include "airlinePartner.hpp"

TEST(billingServiceCharge) {
    airlinePartner ap("LH", "Lufthansa", 10000.0);
    billingService bs("INV-");
    double fee = bs.chargeLandingAndHandling(ap, 100, 2);
    CHECK_CLOSE(1740.0, fee, 0.001);
}
