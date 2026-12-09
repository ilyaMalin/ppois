#include "ticket.hpp"

ticket::ticket(std::string code, std::string flightNumber, double price)
    : code(std::move(code)), flightNumber(std::move(flightNumber)), seatNumber(""), price(price), refunded(false)
{
    if (this->code.empty() || price < 0.0)
    {
        throw invalidTicketException("Invalid ticket");
    }
}

void ticket::assignSeat(const std::string &seat)
{
    if (refunded || seat.empty())
    {
        throw invalidTicketException("Cannot assign seat");
    }

    seatNumber = seat;
}

double ticket::issueRefund(double penaltyRate)
{
    if (refunded)
    {
        throw invalidTicketException("Already refunded");
    }

    refunded = true;
    return price * (1.0 - std::clamp(penaltyRate, 0.0, 1.0));
}

bool ticket::isValidForTravel() const
{
    return !refunded && !flightNumber.empty();
}
