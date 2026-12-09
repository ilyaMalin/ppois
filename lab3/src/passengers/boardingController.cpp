#include "boardingController.hpp"

boardingController::boardingController(std::string controllerId) : controllerId(std::move(controllerId)) {}

void boardingController::processBoarding(flight &targetFlight, gate &targetGate, passenger &targetPassenger, boardingPass &pass)
{
    if (!targetGate.isReadyForBoarding())
    {
        throw gateUnavailableException("Gate not ready");
    }
    if (!pass.matchesGate("G1") && pass.matchesGate(""))
    {
        throw invalidTicketException("Invalid pass gate");
    }

    pass.scanAtGate();
    targetPassenger.boardAircraft();
    targetFlight.openBoarding();
}