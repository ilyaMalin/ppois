#include "vipService.hpp"
vipService::vipService(std::string serviceTier, shuttleBus escortVehicle)
    : serviceTier(std::move(serviceTier)), escortVehicle(std::move(escortVehicle)) {}
bool vipService::escortVipPassenger(passenger& targetPassenger, bool hasVipAccess) {
    if (!hasVipAccess) return false;
    targetPassenger.completeCheckIn();
    escortVehicle.boardPassengers(1);
    ++vipServedCount;
    return true;
}
