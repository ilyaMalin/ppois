#include "cabin.hpp"

cabin::cabin(unsigned int place)
{
    for (unsigned int i = 0; i < place; ++i)
    {
        seat[static_cast<int>(i)] = false;
    }
}

bool cabin::isSeatTaken(int seatNumber) const
{
    auto it = seat.find(seatNumber);
    if (it == seat.end())
    {
        throw invalidTicketException("Seat does not exist");
    }

    return it->second;
}

void cabin::setSeat(int seatNumber)
{
    auto it = seat.find(seatNumber);
    if (it == seat.end())
    {
        throw invalidTicketException("Seat does not exist");
    }
    else if (it->second)
    {
        throw seatAlreadyTakenException("Seat already taken");
    }

    it->second = true;
}

void cabin::vacateSeat(int seatNumber)
{
    auto it = seat.find(seatNumber);
    if (it == seat.end())
    {
        throw invalidTicketException("Seat does not exist");
    }

    it->second = false;
}

unsigned int cabin::getAmountSeat() const
{
    return static_cast<unsigned int>(seat.size());
}