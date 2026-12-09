#include "checkInDesk.hpp"
checkInDesk::checkInDesk(std::string deskCode) : deskCode(std::move(deskCode)), open(true), servedPassengers(0) {}
void checkInDesk::checkInPassenger(passenger& targetPassenger, baggage& targetBaggage) {
    if (!open) throw gateUnavailableException("Desk closed");
    targetPassenger.completeCheckIn();
    targetBaggage.markChecked();
    ++servedPassengers;
}
void checkInDesk::setOpen(bool state) { open = state; }
