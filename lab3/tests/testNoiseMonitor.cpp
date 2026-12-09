#include <UnitTest++/UnitTest++.h>
#include "noiseMonitor.hpp"

TEST(noiseMonitorMeasurement) {
    noiseMonitor nm("NM-1", 85.0);
    CHECK(nm.recordMeasurement(78.5));
    CHECK(!nm.recordMeasurement(92.0));
}
