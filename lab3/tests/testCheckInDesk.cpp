#include <UnitTest++/UnitTest++.h>
#include "checkInDesk.hpp"
#include "passenger.hpp"
#include "baggage.hpp"

TEST(checkInDeskFlow) {
    checkInDesk cid("CHK-01");
    passenger p("AB999888", "Elena Volkova");
    baggage b("TAG-99", 15.0, 23.0);
    cid.checkInPassenger(p, b);
    cid.setOpen(false);
    CHECK_THROW(cid.checkInPassenger(p, b), gateUnavailableException);
}
