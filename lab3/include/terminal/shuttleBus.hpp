#ifndef SHUTTLEBUS_HPP
#define SHUTTLEBUS_HPP

#include "exceptions.hpp"
#include <string>

class shuttleBus {
private:
    std::string busId;
    int seatCapacity;
    int passengersOnBoard;

public:
    shuttleBus(std::string busId, int seatCapacity = 40);
    int boardPassengers(int count);
    void disembarkAll();
};

#endif
