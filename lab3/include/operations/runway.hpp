#ifndef RUNWAY_HPP

#define RUNWAY_HPP
#include "exceptions.hpp"
#include <string>

class runway
{
private:
    std::string code;
    int lengthMeters;
    bool occupied;
    bool icy;

public:
    runway(std::string, int);
    bool supportsAircraftWeight(int) const;
    void reserveForOperation();
    void freeRunway();
    void updateSurfaceCondition(bool);
};

#endif