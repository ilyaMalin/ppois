#include "baggage.hpp"

baggage::baggage(std::string tagId, double weightKg, double maxAllowedKg)
    : tagId(std::move(tagId)), weightKg(weightKg), maxAllowedKg(maxAllowedKg), checked(false)
{
    if (weightKg < 0.0 || maxAllowedKg <= 0.0)
    {
        throw invalidFlightDataException("Invalid weight");
    }
    if (weightKg > maxAllowedKg * 1.5)
    {
        throw baggageOverweightException("Overweight baggage");
    }
}

double baggage::overweightFee(double ratePerKg) const
{
    return weightKg <= maxAllowedKg ? 0.0 : (weightKg - maxAllowedKg) * ratePerKg;
}

void baggage::markChecked()
{
    checked = true;
}