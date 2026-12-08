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
    auto findSeat = seat.find(seatNumber);
    if (findSeat == seat.end())
    {
        throw invalidTicketException("Seat does not exist");
    }

    return findSeat->second;
}

void cabin::setSeat(int seatNumber)
{
    auto findSeat = seat.find(seatNumber);
    if (findSeat == seat.end())
    {
        throw invalidTicketException("Seat does not exist");
    }
    else if (findSeat->second)
    {
        throw seatAlreadyTakenException("Seat already taken");
    }

    findSeat->second = true;
}

void cabin::vacateSeat(int seatNumber)
{
    auto findSeat = seat.find(seatNumber);
    if (findSeat == seat.end())
    {
        throw invalidTicketException("Seat does not exist");
    }

    findSeat->second = false;
}

unsigned int cabin::getAmountSeat() const
{
    return static_cast<unsigned int>(seat.size());
}