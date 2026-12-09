#include <UnitTest++/UnitTest++.h>
#include "notificationService.hpp"
#include "flight.hpp"

TEST(notificationServiceDelay) {
    notificationService ns("EMAIL");
    flight fl("B2-606", "MSQ", "TBS");
    fl.addDelay(45);
    CHECK_EQUAL(120, ns.notifyFlightDelay(fl, 120));
}
