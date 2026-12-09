#ifndef CARGOMANIFEST_HPP

#define CARGOMANIFEST_HPP
#include "exceptions.hpp"
#include <string>

class cargoManifest
{
private:
    std::string manifestId;
    double maxPayloadKg;
    double currentWeightKg;

public:
    cargoManifest(std::string, double);
    void addCargoItem(const std::string &, double);
    double remainingCapacityKg() const;
};

#endif