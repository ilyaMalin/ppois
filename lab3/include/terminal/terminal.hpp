#ifndef TERMINAL_HPP

#define TERMINAL_HPP
#include "exceptions.hpp"
#include <algorithm>
#include <string>

class terminal
{
private:
    std::string name;
    int gateCapacity;
    int currentPassengers;
    bool active;

public:
    terminal(std::string, int);
    bool admitPassengers(int);
    void releasePassengers(int);
    double occupancyRatio() const;
    void toggleActive(bool);
};

#endif