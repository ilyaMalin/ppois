#ifndef ANALYTICSREPORT_HPP

#define ANALYTICSREPORT_HPP
#include "exceptions.hpp"
#include <string>
#include <algorithm>

class analyticsReport
{
private:
    std::string periodLabel;
    int totalFlights;
    int delayedFlights;

public:
    analyticsReport(std::string, int, int);
    double punctualityRate() const;
    std::string summaryText() const;
};

#endif