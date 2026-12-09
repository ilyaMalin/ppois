#include "gate.hpp"
gate::gate(std::string id, bool jetBridgeReady)
    : id(std::move(id)), occupied(false), jetBridgeReady(jetBridgeReady), assignedFlightCode("") {}
void gate::assignFlight(const std::string& flightCode) {
    if (occupied) throw gateUnavailableException("Gate occupied");
    if (flightCode.empty()) throw invalidFlightDataException("Empty flight code");
    occupied = true;
    assignedFlightCode = flightCode;
}
void gate::releaseGate() { occupied = false; assignedFlightCode.clear(); }
bool gate::isReadyForBoarding() const { return occupied && jetBridgeReady; }
