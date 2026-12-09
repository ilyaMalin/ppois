#ifndef SLOTCOORDINATOR_HPP

#define SLOTCOORDINATOR_HPP
#include "exceptions.hpp"
#include <map>
#include <string>
#include <algorithm>

class slotCoordinator
{
private:
    std::string hubCode;
    std::map<std::string, int> allocatedSlots;

public:
    explicit slotCoordinator(std::string);
    bool requestSlot(const std::string &, int, int = 100);
    void releaseSlots(const std::string &, int);
};

#endif