#include <UnitTest++/UnitTest++.h>
#include "pilot.hpp"

TEST(PilotClearedWhenAllRequirementsAreMet)
{
    pilot p("LIC-123", 100);

    CHECK(p.isClearedForFlight(100));
    CHECK(p.isClearedForFlight(80));
}

TEST(PilotNotClearedWhenHoursAreInsufficient)
{
    pilot p("LIC-123", 99);

    CHECK(!p.isClearedForFlight(100));
}

TEST(PilotNotClearedWithoutLicense)
{
    pilot p("", 100);

    CHECK(!p.isClearedForFlight(100));
}

TEST(PilotNotClearedWithInvalidMedical)
{
    pilot p("LIC-123", 100, false);

    CHECK(!p.isClearedForFlight(100));
}

TEST(PilotMedicalCanBeRenewed)
{
    pilot p("LIC-123", 100, false);

    CHECK(!p.isClearedForFlight(100));

    p.renewMedical(true);

    CHECK(p.isClearedForFlight(100));
}

TEST(PilotMedicalCanBeRevoked)
{
    pilot p("LIC-123", 100);

    CHECK(p.isClearedForFlight(100));

    p.renewMedical(false);

    CHECK(!p.isClearedForFlight(100));
}