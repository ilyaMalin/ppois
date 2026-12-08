#ifndef FLIGHT_HPP

#define FLIGHT_HPP
#include "exceptions.hpp"
#include <string>

class flight
{
private:
    std::string flightNumber;
    std::string origin;
    std::string destination;
    int delayMinutes;
    bool boardingOpen;
    bool departed;

public:
    flight(std::string, std::string, std::string);
    const std::string &getFlightNumber() const;
    void addDelay(int);
    void openBoarding();
    void closeBoarding();
    bool markDeparted();
    int effectiveDuration(int) const;
};

#endif