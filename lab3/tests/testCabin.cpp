#include <UnitTest++/UnitTest++.h>
#include "cabin.hpp"

TEST(cabinSeatsOperations) {
    cabin c(5);
    CHECK_EQUAL(5u, c.getAmountSeat());
    CHECK(!c.isSeatTaken(1));
    c.setSeat(1);
    CHECK(c.isSeatTaken(1));
    CHECK_THROW(c.setSeat(1), seatAlreadyTakenException);
    c.vacateSeat(1);
    CHECK(!c.isSeatTaken(1));
    CHECK_THROW(c.isSeatTaken(999), invalidTicketException);
}
