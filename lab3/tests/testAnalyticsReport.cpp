#include <UnitTest++/UnitTest++.h>
#include "analyticsReport.hpp"

TEST(analyticsReportPunctuality) {
    analyticsReport ar("DEC-2026", 200, 20);
    CHECK_CLOSE(90.0, ar.punctualityRate(), 0.001);
    CHECK(!ar.summaryText().empty());
}
