#include <UnitTest++/UnitTest++.h>
#include "cargoManifest.hpp"

TEST(cargoManifestPayload) {
    cargoManifest cm("MAN-1", 300.0);
    cm.addCargoItem("Sensors", 100.0);
    CHECK_CLOSE(200.0, cm.remainingCapacityKg(), 0.001);
    CHECK_THROW(cm.addCargoItem("Turbine", 250.0), baggageOverweightException);
}
