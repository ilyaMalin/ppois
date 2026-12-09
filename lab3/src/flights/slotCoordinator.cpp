#include "slotCoordinator.hpp"

slotCoordinator::slotCoordinator(std::string hubCode) : hubCode(std::move(hubCode)) {}

bool slotCoordinator::requestSlot(const std::string &airlineCode, int count, int maxTotalSlots)
{
    int total = count;
    for (const auto &[_, slot] : allocatedSlots)
    {
        total += slot;
    }

    if (total > maxTotalSlots || count <= 0)
    {
        return false;
    }

    allocatedSlots[airlineCode] += count;
    return true;
}

void slotCoordinator::releaseSlots(const std::string &airlineCode, int count)
{
    auto slot = allocatedSlots.find(airlineCode);
    if (slot != allocatedSlots.end())
    {
        slot->second = std::max(0, slot->second - count);
    }
}