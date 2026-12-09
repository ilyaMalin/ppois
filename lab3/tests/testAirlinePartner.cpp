#include <UnitTest++/UnitTest++.h>
#include "airlinePartner.hpp"

TEST(airlinePartnerCredit) {
    airlinePartner ap("B2", "Belavia", 1000.0);
    ap.payAirportFee(400.0);
    ap.topUpCredit(200.0);
    CHECK_THROW(ap.payAirportFee(5000.0), fuelShortageException);
}
