#include "emergencyResponse.hpp"
emergencyResponse::emergencyResponse(std::string unitCode) : unitCode(std::move(unitCode)), dispatched(false) {}
void emergencyResponse::respondToIncident(const std::string& runwayCode, const std::string& incidentType) {
    dispatched = true;
    throw securityAlertException("Emergency " + incidentType + " on " + runwayCode);
}
void emergencyResponse::standDown() { dispatched = false; }
