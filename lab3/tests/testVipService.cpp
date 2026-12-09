#include <UnitTest++/UnitTest++.h>
#include "vipService.hpp"
#include "shuttleBus.hpp"
#include "passenger.hpp"

TEST(vipServiceEscort) {
    shuttleBus sb("VIP-1", 5);
    passenger p("VIP999000", "Viktor Orlov");
    vipService vs("PLATINUM", sb);
    CHECK(vs.escortVipPassenger(p, true));
    CHECK(!vs.escortVipPassenger(p, false));
}
