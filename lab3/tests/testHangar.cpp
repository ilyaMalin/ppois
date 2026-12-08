#include <UnitTest++/UnitTest++.h>
#include <memory>
#include "hangar.hpp"
#include "plane.hpp"

TEST(hangarStorageAndRepair) {
    hangar h(1);
    auto p1 = std::make_shared<plane>();
    auto p2 = std::make_shared<plane>();
    p1->setStatusState(2);
    CHECK(h.appendPlane(p1));
    CHECK(!h.appendPlane(p2));
    h.repairPlane(p1->getId());
    CHECK_EQUAL(0, p1->getStatusState());
    CHECK(h.erasePlane(p1->getId()));
    CHECK(!h.erasePlane(p1->getId()));
    CHECK_THROW(h.appendPlane(nullptr), invalidFlightDataException);
}
