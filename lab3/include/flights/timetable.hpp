#ifndef TIMETABLE_HPP

#define TIMETABLE_HPP
#include "exceptions.hpp"
#include <string>
#include <vector>
#include <algorithm>
#include "flight.hpp"

class timetable
{
private:
    std::string dateLabel;
    std::vector<flight> flights;

public:
    explicit timetable(std::string);
    void addFlight(const flight &);
    int countDelayedFlights() const;
    flight findFlight(const std::string &) const;
};

#endif