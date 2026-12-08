#include <UnitTest++/UnitTest++.h>
#include "securityManager.hpp"
#include "securityCheckpoint.hpp"

TEST(securityManagerCheckpoints) {
    securityManager sm("Chief");
    sm.addCheckpoint(securityCheckpoint("L1"));
    CHECK(!sm.hasAnyAlert());
    CHECK(sm.maxWaitMinutes() >= 0);
}
