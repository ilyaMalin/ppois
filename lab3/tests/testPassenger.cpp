#include <UnitTest++/UnitTest++.h>
#include "passenger.hpp"

TEST(passengerCheckInAndBoarding) {
    passenger p("MP123456", "Alexey Petrov");
    CHECK(p.validatePassport());
    CHECK_THROW(p.boardAircraft(), invalidTicketException);
    p.completeCheckIn();
    p.boardAircraft();
}
