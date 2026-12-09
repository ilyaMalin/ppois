#ifndef EMERGENCYRESPONSE_HPP
#define EMERGENCYRESPONSE_HPP

#include "exceptions.hpp"
#include <string>

class emergencyResponse {
private:
    std::string unitCode;
    bool dispatched;

public:
    explicit emergencyResponse(std::string unitCode);
    void respondToIncident(const std::string& runwayCode, const std::string& incidentType);
    void standDown();
};

#endif
