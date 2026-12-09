#include "noiseMonitor.hpp"
noiseMonitor::noiseMonitor(std::string stationId, double maxAllowedDb) : stationId(std::move(stationId)), maxAllowedDb(maxAllowedDb), violationsCount(0) {}
bool noiseMonitor::recordMeasurement(double decibels) {
    if (decibels > maxAllowedDb) { ++violationsCount; return false; }
    return true;
}
