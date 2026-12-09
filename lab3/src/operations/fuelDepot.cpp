#include "fuelDepot.hpp"
fuelDepot::fuelDepot(double availableLiters, double pricePerLiter)
    : availableLiters(availableLiters), pricePerLiter(pricePerLiter) {
    if (availableLiters < 0.0 || pricePerLiter < 0.0) throw invalidFlightDataException("Invalid fuel depot");
}
double fuelDepot::refuelAircraft(double requestedLiters) {
    if (requestedLiters < 0.0) throw invalidFlightDataException("Negative fuel");
    if (requestedLiters > availableLiters) throw fuelShortageException("Not enough fuel");
    availableLiters -= requestedLiters;
    return requestedLiters * pricePerLiter;
}
void fuelDepot::replenish(double addedLiters) { if (addedLiters > 0.0) availableLiters += addedLiters; }
