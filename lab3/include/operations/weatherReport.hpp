#ifndef WEATHERREPORT_HPP
#define WEATHERREPORT_HPP

#include "exceptions.hpp"

class weatherReport {
private:
    double visibilityKm;
    int windKnots;
    bool stormWarning;

public:
    weatherReport(double visibilityKm, int windKnots, bool stormWarning = false);
    bool isSafeForOperations() const;
    void updateConditions(double vis, int wind, bool storm);
};

#endif
