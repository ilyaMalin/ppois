#include "airportSystem.hpp"

airportSystem::airportSystem(std::string systemName, airport mainAirport)
    : systemName(std::move(systemName)), mainAirport(std::move(mainAirport)),
      flightTimetable("TODAY"), billing("INV-"), notifications("SMS"), mainHangar(10) {}

void airportSystem::scheduleFlight(const flight &item)
{
    flightTimetable.addFlight(item);
}

void airportSystem::delayAndNotifyFlight(const std::string &flightNumber, int extraMinutes, int passengers)
{
    flight f(flightNumber, "MSQ", "LED");
    f.addDelay(extraMinutes);
    flightTimetable.addFlight(f);
    notifications.notifyFlightDelay(f, passengers);
}

double airportSystem::settlePartnerInvoice(airlinePartner &partner, int tons, int hours)
{
    return billing.chargeLandingAndHandling(partner, tons, hours);
}

bool airportSystem::dockPlane(const std::shared_ptr<plane> &targetPlane)
{
    return mainHangar.appendPlane(targetPlane);
}