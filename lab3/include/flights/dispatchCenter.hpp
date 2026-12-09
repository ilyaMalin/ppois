#ifndef DISPATCHCENTER_HPP
#define DISPATCHCENTER_HPP

#include "exceptions.hpp"
#include <string>
#include "airport.hpp"
#include "weatherReport.hpp"
#include "flight.hpp"
#include "runway.hpp"

class dispatchCenter {
private:
    std::string centerName;
    airport targetAirport;
    weatherReport weather;

public:
    dispatchCenter(std::string centerName, airport targetAirport, weatherReport weather);
    bool clearFlightForDeparture(flight& targetFlight, runway& targetRunway);
    void refreshWeather(double vis, int wind, bool storm);
};

#endif
