#include <UnitTest++/UnitTest++.h>
#include "securityCheckpoint.hpp"

TEST(securityCheckpointWaitAndAlert) {
    securityCheckpoint sc("SEC-1");
    CHECK_EQUAL(0, sc.estimatedWaitMinutes(45));
    CHECK_THROW(sc.triggerAlert("Bag scan"), securityAlertException);
    sc.clearAlert();
}
