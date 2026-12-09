#ifndef BORDERCONTROLSERVICE_HPP

#define BORDERCONTROLSERVICE_HPP
#include "exceptions.hpp"
#include <string>
#include "passportControl.hpp"
#include "customsControl.hpp"

class borderControlService
{
private:
    std::string stationName;
    passportControl passportCtrl;
    customsControl customsCtrl;

public:
    borderControlService(std::string, passportControl, customsControl);
    bool clearPassengerEntry(const std::string &, int, double, bool);
};

#endif