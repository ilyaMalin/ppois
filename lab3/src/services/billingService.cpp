#include "billingService.hpp"

billingService::billingService(std::string invoicePrefix)
    : invoicePrefix(std::move(invoicePrefix)), totalCollected(0.0) {}

double billingService::chargeLandingAndHandling(airlinePartner &partner, int aircraftTons, int serviceHours)
{
    double total = aircraftTons * 15.0 + serviceHours * 120.0;
    partner.payAirportFee(total);
    totalCollected += total;
    return total;
}