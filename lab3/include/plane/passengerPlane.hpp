#ifndef PASSENGERPLANE_HPP

#define PASSENGERPLANE_HPP
#include "exceptions.hpp"
#include <set>
#include <string>
#include "plane.hpp"
#include "cabin.hpp"

class passengerPlane : public plane
{
private:
    cabin passengerCabin;

public:
    explicit passengerPlane(const std::string &);
    unsigned int getAmountSeat() const;
    void setSeat(const std::set<int> &);
    void vacateSeat(const std::set<int> &);
};

#endif