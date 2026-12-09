#include <UnitTest++/UnitTest++.h>
#include "passportControl.hpp"

TEST(passportControlVerification) {
    passportControl pc("PASS-1", false);
    CHECK(pc.verifyDocument("AB12345", 4));
    CHECK(!pc.verifyDocument("12", 12));
    pc.toggleStrictMode(true);
    CHECK(!pc.verifyDocument("AB12345", 4));
    CHECK(pc.verifyDocument("AB12345", 8));
}
