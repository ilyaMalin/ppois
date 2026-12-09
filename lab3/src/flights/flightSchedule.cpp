#include "flightSchedule.hpp"
flightSchedule::flightSchedule(std::string seasonCode) : seasonCode(std::move(seasonCode)) {}
void flightSchedule::setRouteFrequency(const std::string& route, int flightsPerWeek) {
    if (flightsPerWeek < 0) throw invalidFlightDataException("Negative frequency");
    routeFrequencyPerWeek[route] = flightsPerWeek;
}
int flightSchedule::totalWeeklyFlights() const {
    int sum = 0;
    for (const auto& [_, freq] : routeFrequencyPerWeek) sum += freq;
    return sum;
}
