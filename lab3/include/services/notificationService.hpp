#ifndef NOTIFICATIONSERVICE_HPP
#define NOTIFICATIONSERVICE_HPP

#include "exceptions.hpp"
#include <string>
#include "flight.hpp"

class notificationService {
private:
    std::string channel;
    int sentCount;

public:
    explicit notificationService(std::string channel = "SMS");
    int notifyFlightDelay(const flight& targetFlight, int passengerCount);
};

#endif
