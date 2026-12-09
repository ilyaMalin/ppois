#ifndef RESERVATIONSYSTEM_HPP
#define RESERVATIONSYSTEM_HPP

#include "exceptions.hpp"
#include <map>
#include <set>
#include <string>

class reservationSystem {
private:
    std::map<std::string, std::set<std::string>> takenSeatsByFlight;

public:
    reservationSystem() = default;
    void reserveSeat(const std::string& flightNumber, const std::string& seat);
    void cancelSeat(const std::string& flightNumber, const std::string& seat);
    int bookedCount(const std::string& flightNumber) const;
};

#endif
