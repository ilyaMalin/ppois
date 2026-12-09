#ifndef GATE_HPP
#define GATE_HPP

#include "exceptions.hpp"
#include <string>

class gate {
private:
    std::string id;
    bool occupied;
    bool jetBridgeReady;
    std::string assignedFlightCode;

public:
    gate(std::string id, bool jetBridgeReady = true);
    void assignFlight(const std::string& flightCode);
    void releaseGate();
    bool isReadyForBoarding() const;
};

#endif
