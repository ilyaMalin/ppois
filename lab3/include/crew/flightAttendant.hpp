#ifndef FLIGHTATTENDANT_HPP

#define FLIGHTATTENDANT_HPP
#include "exceptions.hpp"
#include <string>

class flightAttendant
{
private:
    std::string badgeId;
    std::string language;
    bool safetyCertified;

public:
    flightAttendant(std::string, std::string, bool = true);
    bool canServeFlight(const std::string &) const;
    void updateCertification(bool);
};

#endif