#include "weatherReport.hpp"
weatherReport::weatherReport(double visibilityKm, int windKnots, bool stormWarning)
    : visibilityKm(visibilityKm), windKnots(windKnots), stormWarning(stormWarning) {}
bool weatherReport::isSafeForOperations() const { return !stormWarning && visibilityKm >= 1.0 && windKnots <= 35; }
void weatherReport::updateConditions(double vis, int wind, bool storm) { visibilityKm = vis; windKnots = wind; stormWarning = storm; }
