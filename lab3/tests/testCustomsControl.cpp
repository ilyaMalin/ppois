#include <UnitTest++/UnitTest++.h>
#include "customsControl.hpp"

TEST(customsControlDeclaration) {
    customsControl cc("CUST-1");
    CHECK(cc.inspectDeclaration(500.0, false));
    CHECK(!cc.inspectDeclaration(1500.0, true));
    cc.setGreenChannel(false);
    CHECK(!cc.inspectDeclaration(600.0, false));
}
