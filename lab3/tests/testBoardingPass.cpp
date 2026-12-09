#include <UnitTest++/UnitTest++.h>
#include "boardingPass.hpp"

TEST(boardingPassScan) {
    boardingPass bp("BP-1", "G2", "8A");
    CHECK(bp.matchesGate("G2"));
    CHECK(!bp.matchesGate("G3"));
    CHECK(bp.scanAtGate());
    CHECK(!bp.scanAtGate());
}
