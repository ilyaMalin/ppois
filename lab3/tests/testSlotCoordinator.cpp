#include <UnitTest++/UnitTest++.h>
#include "slotCoordinator.hpp"

TEST(slotCoordinatorAllocation) {
    slotCoordinator sc("MSQ");
    CHECK(sc.requestSlot("B2", 10, 50));
    CHECK(!sc.requestSlot("B2", 45, 50));
    sc.releaseSlots("B2", 5);
    CHECK(sc.requestSlot("B2", 5, 50));
}
