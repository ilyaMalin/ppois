#ifndef AIRLINEPARTNER_HPP

#define AIRLINEPARTNER_HPP
#include "exceptions.hpp"
#include <string>

class airlinePartner
{
private:
    std::string iataCode;
    std::string airlineName;
    double creditBalance;

public:
    airlinePartner(std::string, std::string, double = 10000.0);
    void payAirportFee(double);
    void topUpCredit(double);
};

#endif