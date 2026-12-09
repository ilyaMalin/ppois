#include <UnitTest++/UnitTest++.h>
#include "emergencyResponse.hpp"

TEST(emergencyResponseIncident) {
    emergencyResponse er("RESCUE-1");
    CHECK_THROW(er.respondToIncident("13L", "Smoke"), securityAlertException);
    er.standDown();
}
