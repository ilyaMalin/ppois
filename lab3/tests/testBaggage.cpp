#include <UnitTest++/UnitTest++.h>
#include "baggage.hpp"

TEST(baggageFeeCalculation) {
    baggage b1("BG-1", 20.0, 23.0);
    CHECK_CLOSE(0.0, b1.overweightFee(10.0), 0.001);
    b1.markChecked();
    baggage b2("BG-2", 28.0, 23.0);
    CHECK_CLOSE(50.0, b2.overweightFee(10.0), 0.001);
    CHECK_THROW(baggage("BG-3", 100.0, 20.0), baggageOverweightException);
}
