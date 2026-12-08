#ifndef AIRPORT_HPP

#define AIRPORT_HPP
#include "exceptions.hpp"
#include <string>

class airport
{
private:
    std::string code;
    std::string city;
    int terminalCount;
    bool operational;
    int runwayCount = 2;

public:
    airport(std::string, std::string, int = 2);
    bool canOperateFlight(double) const;
    int estimateDailyCapacity(int) const;
    void closeAirport(const std::string &);
    void reopenAirport();
};

#endif