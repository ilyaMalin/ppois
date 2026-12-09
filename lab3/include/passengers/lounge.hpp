#ifndef LOUNGE_HPP
#define LOUNGE_HPP

#include "exceptions.hpp"
#include <string>

class lounge {
private:
    std::string name;
    int capacity;
    int currentGuests;

public:
    lounge(std::string name, int capacity);
    bool admitGuest(bool hasVipAccess);
    void leaveGuest();
};

#endif
