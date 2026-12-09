#include "customsControl.hpp"

customsControl::customsControl(std::string zoneCode)
    : zoneCode(std::move(zoneCode)), greenChannelOpen(true), inspectedCount(0) {}

bool customsControl::inspectDeclaration(double declaredValueEur, bool hasGoodsToDeclare)
{
    ++inspectedCount;
    if (hasGoodsToDeclare && declaredValueEur > 1000.0)
    {
        return false;
    }

    return greenChannelOpen || declaredValueEur <= 430.0;
}

void customsControl::setGreenChannel(bool open)
{
    greenChannelOpen = open;
}
