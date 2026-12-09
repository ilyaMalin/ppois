#include "dispatchCenter.hpp"

dispatchCenter::dispatchCenter(std::string centerName, airport targetAirport, weatherReport weather)
    : centerName(std::move(centerName)), targetAirport(std::move(targetAirport)), weather(std::move(weather)) {}
bool dispatchCenter::clearFlightForDeparture(flight &targetFlight, runway &targetRunway)
{
    if (!weather.isSafeForOperations())
        throw weatherRestrictionException("Bad weather");
    if (!targetAirport.canOperateFlight(5.0))
        return false;
    targetRunway.reserveForOperation();
    targetFlight.openBoarding();
    return true;
}
void dispatchCenter::refreshWeather(double vis, int wind, bool storm) { weather.updateConditions(vis, wind, storm); }
