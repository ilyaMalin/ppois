#include "notificationService.hpp"
#include <algorithm>
notificationService::notificationService(std::string channel) : channel(std::move(channel)), sentCount(0) {}
int notificationService::notifyFlightDelay(const flight& targetFlight, int passengerCount) {
    int sent = std::max(0, passengerCount) * targetFlight.effectiveDuration(1) / std::max(1, targetFlight.effectiveDuration(1));
    sentCount += sent;
    return sent;
}
