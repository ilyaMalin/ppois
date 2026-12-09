#ifndef BOARDINGCONTROLLER_HPP

#define BOARDINGCONTROLLER_HPP
#include "exceptions.hpp"
#include <string>
#include "flight.hpp"
#include "gate.hpp"
#include "passenger.hpp"
#include "boardingPass.hpp"

class boardingController
{
private:
    std::string controllerId;

public:
    explicit boardingController(std::string);
    void processBoarding(flight &, gate &, passenger &, boardingPass &);
};

#endif