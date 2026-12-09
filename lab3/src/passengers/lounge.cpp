#include "lounge.hpp"
#include <algorithm>
#include <utility>

lounge::lounge(std::string name, int capacity)
    : name(std::move(name)), capacity(capacity), currentGuests(0) {}

bool lounge::admitGuest(bool hasVipAccess) {
    if (!hasVipAccess || currentGuests >= capacity) return false;
    ++currentGuests;
    return true;
}

void lounge::leaveGuest() {
    if (currentGuests > 0) --currentGuests;
}
