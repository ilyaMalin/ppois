#include "timetable.hpp"

timetable::timetable(std::string dateLabel) : dateLabel(std::move(dateLabel)) {}

void timetable::addFlight(const flight &item)
{
    flights.push_back(item);
}

int timetable::countDelayedFlights() const
{
    int count = std::count_if(flights.begin(), flights.end(), [](const flight &flight)
                              { return flight.effectiveDuration(60) > 60; });

    return count;
}

flight timetable::findFlight(const std::string &flightNumber) const
{
    for (const auto &flight : flights)
    {
        if (flight.getFlightNumber() == flightNumber)
        {
            return flight;
        }
    }

    throw flightNotFoundException("Flight not found");
}