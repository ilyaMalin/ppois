#ifndef BILLINGSERVICE_HPP

#define BILLINGSERVICE_HPP
#include "exceptions.hpp"
#include <string>
#include "airlinePartner.hpp"

class billingService
{
private:
    std::string invoicePrefix;
    double totalCollected;

public:
    explicit billingService(std::string);
    double chargeLandingAndHandling(airlinePartner &, int, int);
};

#endif