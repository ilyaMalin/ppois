#ifndef PASSENGERPLANE_SPP

#define PASSENGERPLANE_SPP
#include "plane.hpp"

class passengerPlane : public plane
{
private:
    cabin cabin;

public:
    passengerPlane(const std::string &);
    unsigned int getAmountSeat() const;
    void setSeat(const std::set<int> &);
    void vacateSeat(const std::set<int> &);
};

#endif