#ifndef PASSENGER_HPP

#define PASSENGER_HPP
#include "exceptions.hpp"
#include <string>

class passenger
{
private:
    std::string passportNumber;
    std::string fullName;
    bool checkedIn;
    bool boarded;

public:
    passenger(std::string, std::string);
    bool validatePassport() const;
    void completeCheckIn();
    void boardAircraft();
};

#endif