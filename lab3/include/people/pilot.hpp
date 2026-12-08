#ifndef PILOT_HPP

#define PILOT_HPP
#include "exceptions.hpp"
#include <string>

class pilot
{
private:
    std::string licenseCode;
    int totalHours;
    bool medicalValid;

public:
    pilot(std::string, int, bool = true);
    bool isClearedForFlight(int) const;
    void renewMedical(bool);
};

#endif