#include "reservationSystem.hpp"
void reservationSystem::reserveSeat(const std::string& flightNumber, const std::string& seat) {
    if (!takenSeatsByFlight[flightNumber].insert(seat).second) throw seatAlreadyTakenException("Seat taken");
}
void reservationSystem::cancelSeat(const std::string& flightNumber, const std::string& seat) {
    takenSeatsByFlight[flightNumber].erase(seat);
}
int reservationSystem::bookedCount(const std::string& flightNumber) const {
    auto it = takenSeatsByFlight.find(flightNumber);
    return it == takenSeatsByFlight.end() ? 0 : static_cast<int>(it->second.size());
}
