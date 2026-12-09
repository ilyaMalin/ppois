#include <UnitTest++/UnitTest++.h>
#include "borderControlService.hpp"
#include "passportControl.hpp"
#include "customsControl.hpp"

TEST(borderControlServiceEntry) {
    passportControl pc("PC-1", false);
    customsControl cc("CC-1");
    borderControlService bcs("Border1", pc, cc);
    CHECK(bcs.clearPassengerEntry("PX123456", 6, 200.0, false));
}
