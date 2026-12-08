#ifndef CABIN_HPP

#define CABIN_HPP
#include "exceptions.hpp"
#include <map>

class cabin
{
private:
    std::map<int, bool> seat;

public:
    explicit cabin(unsigned int = 100);
    bool isSeatTaken(int) const;
    void setSeat(int);
    void vacateSeat(int);
    unsigned int getAmountSeat() const;
};

#endif
