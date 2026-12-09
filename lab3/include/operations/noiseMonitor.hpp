#ifndef NOISEMONITOR_HPP
#define NOISEMONITOR_HPP

#include "exceptions.hpp"
#include <string>

class noiseMonitor {
private:
    std::string stationId;
    double maxAllowedDb;
    int violationsCount;

public:
    noiseMonitor(std::string stationId, double maxAllowedDb = 85.0);
    bool recordMeasurement(double decibels);
};

#endif
