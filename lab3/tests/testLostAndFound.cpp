#include <UnitTest++/UnitTest++.h>
#include "lostAndFound.hpp"

TEST(lostAndFoundClaim) {
    lostAndFound lf("LF-1");
    lf.registerLostItem("Black umbrella");
    CHECK(lf.claimItem("Black umbrella"));
    CHECK(!lf.claimItem("Black umbrella"));
}
