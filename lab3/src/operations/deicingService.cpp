#include "deicingService.hpp"
#include <algorithm>
#include <utility>

deicingService::deicingService(std::string padCode, double fluidLiters)
    : padCode(std::move(padCode)), fluidLiters(fluidLiters) {}

bool deicingService::deiceAircraft(aircraft& targetAircraft, double litersNeeded) {
    (void)targetAircraft;
    if (litersNeeded > fluidLiters) return false;
    fluidLiters -= litersNeeded;
    return true;
}

void deicingService::refillFluid(double liters) {
    if (liters > 0.0) fluidLiters += liters;
}
