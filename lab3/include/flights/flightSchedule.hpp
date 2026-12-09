#ifndef FLIGHTSCHEDULE_HPP
#define FLIGHTSCHEDULE_HPP

#include "exceptions.hpp"
#include <map>
#include <string>

class flightSchedule {
private:
    std::string seasonCode;
    std::map<std::string, int> routeFrequencyPerWeek;

public:
    explicit flightSchedule(std::string seasonCode);
    void setRouteFrequency(const std::string& route, int flightsPerWeek);
    int totalWeeklyFlights() const;
};

#endif
