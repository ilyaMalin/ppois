#ifndef BAGGAGE_HPP

#define BAGGAGE_HPP
#include "exceptions.hpp"
#include <string>

class baggage
{
private:
    std::string tagId;
    double weightKg;
    double maxAllowedKg;
    bool checked;

public:
    baggage(std::string, double, double = 23.0);
    double overweightFee(double) const;
    void markChecked();
};

#endif