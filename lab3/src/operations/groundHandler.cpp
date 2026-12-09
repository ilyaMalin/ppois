#include "groundHandler.hpp"
groundHandler::groundHandler(std::string teamCode, fuelDepot depot) : teamCode(std::move(teamCode)), depot(std::move(depot)) {}
double groundHandler::serviceFlight(double fuelLiters, baggageClaim& claim, int bags) {
    double cost = depot.refuelAircraft(fuelLiters);
    claim.startBelt();
    claim.deliverBags(bags);
    return cost;
}
