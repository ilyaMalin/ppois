#include "cargoManifest.hpp"

cargoManifest::cargoManifest(std::string manifestId, double maxPayloadKg)
    : manifestId(std::move(manifestId)), maxPayloadKg(maxPayloadKg), currentWeightKg(0.0) {}

void cargoManifest::addCargoItem(const std::string &itemName, double weightKg)
{
    if (weightKg <= 0.0)
    {
        throw invalidFlightDataException("Invalid cargo weight");
    }

    if (currentWeightKg + weightKg > maxPayloadKg)
    {
        throw baggageOverweightException("Cargo limit exceeded: " + itemName);
    }

    currentWeightKg += weightKg;
}

double cargoManifest::remainingCapacityKg() const
{
    return maxPayloadKg - currentWeightKg;
}