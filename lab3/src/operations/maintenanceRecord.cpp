#include "maintenanceRecord.hpp"
#include <algorithm>
#include <utility>

maintenanceRecord::maintenanceRecord(std::string tailNumber, std::string description)
    : tailNumber(std::move(tailNumber)), description(std::move(description)), passed(false) {}

void maintenanceRecord::signOff(bool ok) {
    passed = ok;
}

bool maintenanceRecord::requiresFollowUp() const {
    return !passed;
}
