#ifndef TICKET_HPP

#define TICKET_HPP
#include "exceptions.hpp"
#include <string>
#include <algorithm>

class ticket
{
private:
    std::string code;
    std::string flightNumber;
    std::string seatNumber;
    double price;
    bool refunded;

public:
    ticket(std::string, std::string, double);
    void assignSeat(const std::string &);
    double issueRefund(double);
    bool isValidForTravel() const;
};

#endif