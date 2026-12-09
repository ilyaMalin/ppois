#ifndef CUSTOMSCONTROL_HPP

#define CUSTOMSCONTROL_HPP
#include "exceptions.hpp"
#include <string>

class customsControl
{
private:
    std::string zoneCode;
    bool greenChannelOpen;
    int inspectedCount;

public:
    explicit customsControl(std::string);
    bool inspectDeclaration(double, bool);
    void setGreenChannel(bool);
};

#endif