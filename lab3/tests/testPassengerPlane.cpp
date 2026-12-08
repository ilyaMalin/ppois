#include <UnitTest++/UnitTest++.h>
#include <set>
#include "passengerPlane.hpp"

TEST(passengerPlaneCabinSeats) {
    passengerPlane pp("A320");
    CHECK(pp.getAmountSeat() > 0);
    pp.setSeat({0, 1});
    CHECK_THROW(pp.setSeat({0}), seatAlreadyTakenException);
    pp.vacateSeat({0, 1});
}
