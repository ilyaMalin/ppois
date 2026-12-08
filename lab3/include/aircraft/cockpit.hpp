#ifndef COCKPIT_HPP

#define COCKPIT_HPP
#include "exceptions.hpp"
#include <utility>

class cockpit
{
private:
    std::pair<bool, bool> seat{false, false};

public:
    cockpit() = default;
    void setCockpitSeat(int, bool);
    bool isPilotSeatOccupied(int) const;
};

#endif