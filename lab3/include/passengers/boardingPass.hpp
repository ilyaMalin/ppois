#ifndef BOARDINGPASS_HPP

#define BOARDINGPASS_HPP
#include "exceptions.hpp"
#include <string>

class boardingPass
{
private:
    std::string passId;
    std::string gateId;
    std::string seatNumber;
    bool scanned;

public:
    boardingPass(std::string, std::string, std::string);
    bool scanAtGate();
    bool matchesGate(const std::string &) const;
};

#endif