#include "transitDesk.hpp"
transitDesk::transitDesk(std::string deskName, int minConnectionMinutes) : deskName(std::move(deskName)), minConnectionMinutes(minConnectionMinutes) {}
bool transitDesk::canMakeConnection(int arrivalMinutes, int departureMinutes) const {
    return (departureMinutes - arrivalMinutes) >= minConnectionMinutes;
}
