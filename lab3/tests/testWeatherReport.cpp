#include <UnitTest++/UnitTest++.h>
#include "weatherReport.hpp"

TEST(weatherReportSafety) {
    weatherReport wr(5.0, 12, false);
    CHECK(wr.isSafeForOperations());
    wr.updateConditions(0.3, 40, true);
    CHECK(!wr.isSafeForOperations());
}
