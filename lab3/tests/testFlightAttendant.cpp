#include <UnitTest++/UnitTest++.h>
#include "flightAttendant.hpp"

TEST(flightAttendantCertification) {
    flightAttendant fa("FA-10", "DE", true);
    CHECK(fa.canServeFlight("DE"));
    CHECK(fa.canServeFlight("EN"));
    CHECK(!fa.canServeFlight("FR"));
    fa.updateCertification(false);
    CHECK(!fa.canServeFlight("DE"));
}
