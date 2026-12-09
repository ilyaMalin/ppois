#ifndef CHECKINDESK_HPP
#define CHECKINDESK_HPP

#include "exceptions.hpp"
#include <string>
#include "passenger.hpp"
#include "baggage.hpp"

class checkInDesk {
private:
    std::string deskCode;
    bool open;
    int servedPassengers;

public:
    explicit checkInDesk(std::string deskCode);
    void checkInPassenger(passenger& targetPassenger, baggage& targetBaggage);
    void setOpen(bool state);
};

#endif
