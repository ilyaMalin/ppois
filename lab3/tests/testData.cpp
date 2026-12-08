#include <UnitTest++/UnitTest++.h>
#include <sstream>
#include "data.hpp"

TEST(dataTimeAndTimer) {
    data d;
    CHECK(d.getCurrentDate().ok());
    d.startTimer();
    auto elapsed = d.getTimeInFlying();
    CHECK(elapsed.minutes().count() >= 0);
    auto dur = d.endTimer();
    CHECK(dur.count() >= 0);
    std::ostringstream oss;
    oss << d;
    CHECK(!oss.str().empty());
}
