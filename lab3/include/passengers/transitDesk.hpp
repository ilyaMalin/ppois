#ifndef TRANSITDESK_HPP
#define TRANSITDESK_HPP

#include "exceptions.hpp"
#include <string>

class transitDesk {
private:
    std::string deskName;
    int minConnectionMinutes;

public:
    transitDesk(std::string deskName, int minConnectionMinutes = 45);
    bool canMakeConnection(int arrivalMinutes, int departureMinutes) const;
};

#endif
