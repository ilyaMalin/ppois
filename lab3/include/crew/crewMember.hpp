#ifndef CREWMEMBER_HPP
#define CREWMEMBER_HPP

#include "exceptions.hpp"
#include <string>

class crewMember {
private:
    std::string employeeId;
    std::string role;
    int flightHoursThisMonth;
    bool available;

public:
    crewMember(std::string employeeId, std::string role, int flightHoursThisMonth = 0);
    bool canTakeFlight(int flightHours, int maxMonthlyHours = 100) const;
    void logFlightHours(int hours);
    void setAvailability(bool isAvailable);
};

#endif
