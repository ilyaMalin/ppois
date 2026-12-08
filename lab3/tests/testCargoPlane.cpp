#include <UnitTest++/UnitTest++.h>
#include "cargoPlane.hpp"

TEST(cargoPlaneLoadAndUnload) {
    cargoPlane cp(2);
    CHECK_EQUAL(0, cp.getWorkload());
    cp.appendCargo("PalletA");
    CHECK_EQUAL(1, cp.getWorkload());
    cp.appendCargo("PalletB");
    CHECK_EQUAL(2, cp.getWorkload());
    CHECK_THROW(cp.appendCargo("PalletC"), baggageOverweightException);
    auto items = cp.unload();
    CHECK_EQUAL(2u, items.size());
    CHECK_EQUAL(0, cp.getWorkload());
}
