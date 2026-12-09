#include <UnitTest++/UnitTest++.h>
#include "reservationSystem.hpp"

TEST(reservationSystemSeats) {
    reservationSystem rs;
    rs.reserveSeat("B2-700", "3A");
    CHECK_EQUAL(1, rs.bookedCount("B2-700"));
    CHECK_THROW(rs.reserveSeat("B2-700", "3A"), seatAlreadyTakenException);
    rs.cancelSeat("B2-700", "3A");
    CHECK_EQUAL(0, rs.bookedCount("B2-700"));
}
