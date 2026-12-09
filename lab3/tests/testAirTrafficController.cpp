#include <UnitTest++/UnitTest++.h>
#include "airTrafficController.hpp"
#include "runway.hpp"

TEST(airTrafficControllerAuthorization) {
    airTrafficController atc("TWR-1", 2);
    runway rw("01", 3200);
    CHECK(atc.authorizeTakeoff(rw, "B2-10"));
    CHECK(atc.authorizeLanding(rw, "B2-11"));
    CHECK(!atc.authorizeLanding(rw, "B2-12"));
    atc.releaseSectorSlot();
    CHECK(atc.authorizeLanding(rw, "B2-12"));
}
