#include <UnitTest++/UnitTest++.h>
#include "transitDesk.hpp"

TEST(transitDeskConnection) {
    transitDesk td("TR-1", 45);
    CHECK(td.canMakeConnection(600, 660));
    CHECK(!td.canMakeConnection(600, 630));
}
