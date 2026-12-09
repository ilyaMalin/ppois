#include "crewMember.hpp"
crewMember::crewMember(std::string employeeId, std::string role, int flightHoursThisMonth)
    : employeeId(std::move(employeeId)), role(std::move(role)), flightHoursThisMonth(flightHoursThisMonth), available(true) {}
bool crewMember::canTakeFlight(int flightHours, int maxMonthlyHours) const {
    return available && (flightHoursThisMonth + flightHours <= maxMonthlyHours);
}
void crewMember::logFlightHours(int hours) {
    if (hours < 0) throw invalidFlightDataException("Negative hours");
    flightHoursThisMonth += hours;
}
void crewMember::setAvailability(bool isAvailable) { available = isAvailable; }
