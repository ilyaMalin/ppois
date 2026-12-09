#include "shuttleBus.hpp"
#include <algorithm>
shuttleBus::shuttleBus(std::string busId, int seatCapacity) : busId(std::move(busId)), seatCapacity(seatCapacity), passengersOnBoard(0) {}
int shuttleBus::boardPassengers(int count) {
    if (count < 0) throw invalidFlightDataException("Negative count");
    int boarded = std::min(count, seatCapacity - passengersOnBoard);
    passengersOnBoard += boarded;
    return boarded;
}
void shuttleBus::disembarkAll() { passengersOnBoard = 0; }
