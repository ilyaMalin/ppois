#include "analyticsReport.hpp"

analyticsReport::analyticsReport(std::string periodLabel, int totalFlights, int delayedFlights)
    : periodLabel(std::move(periodLabel)), totalFlights(totalFlights), delayedFlights(delayedFlights) {}

double analyticsReport::punctualityRate() const
{
    if (totalFlights <= 0)
    {
        return 100.0;
    }

    int onTime = std::max(0, totalFlights - delayedFlights);
    return (static_cast<double>(onTime) / static_cast<double>(totalFlights)) * 100.0;
}

std::string analyticsReport::summaryText() const
{
    return periodLabel + ": flights=" + std::to_string(totalFlights) + ", delayed=" + std::to_string(delayedFlights);
}