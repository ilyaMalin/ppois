#ifndef AIRPORTSYSTEM_HPP

#define AIRPORTSYSTEM_HPP
#include "exceptions.hpp"
#include <string>
#include <memory>
#include "airport.hpp"
#include "timetable.hpp"
#include "billingService.hpp"
#include "notificationService.hpp"
#include "hangar.hpp"

class airportSystem
{
private:
    std::string systemName;
    airport mainAirport;
    timetable flightTimetable;
    billingService billing;
    notificationService notifications;
    hangar mainHangar;

public:
    airportSystem(std::string, airport);
    void scheduleFlight(const flight &);
    void delayAndNotifyFlight(const std::string &, int, int);
    double settlePartnerInvoice(airlinePartner &, int, int);
    bool dockPlane(const std::shared_ptr<plane> &);
};

#endif