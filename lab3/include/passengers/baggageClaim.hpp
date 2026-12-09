#ifndef BAGGAGECLAIM_HPP

#define BAGGAGECLAIM_HPP
#include "exceptions.hpp"
#include <string>

class baggageClaim
{
private:
    std::string beltId;
    int bagCount;
    bool running;

public:
    explicit baggageClaim(std::string);
    void startBelt();
    void stopBelt();
    int deliverBags(int);
};

#endif