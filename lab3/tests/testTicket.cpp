#include <UnitTest++/UnitTest++.h>
#include "ticket.hpp"

TEST(ticketSeatAndRefund) {
    ticket tk("TK-100", "B2-303", 200.0);
    CHECK(tk.isValidForTravel());
    tk.assignSeat("14C");
    double refund = tk.issueRefund(0.1);
    CHECK_CLOSE(180.0, refund, 0.001);
    CHECK(!tk.isValidForTravel());
    CHECK_THROW(tk.issueRefund(0.1), invalidTicketException);
}
