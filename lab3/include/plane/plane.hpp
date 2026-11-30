#ifndef PLANE_HPP

#define PLANE_HPP
#include <string>
#include "cabin.hpp"
#include "cockpit.hpp"
#include "enum.hpp"
#include <set>
#include <iostream>
#include "data.hpp"

class plane
{
private:
    static unsigned int nextId;
    unsigned int id;
    std::string name;
    cockpit cockpit;

    STATUSPLANEINSKY statusInSky = STATUSPLANEINSKY::WAIT;
    STATUSPLANESTATE statusState = STATUSPLANESTATE::ALLGOOD;

    data timeFly;

public:
    plane();
    virtual ~plane() = default;
    void setName(const std::string &);
    unsigned int getId() const;
    STATUSPLANEINSKY getStatusInSky() const;
    STATUSPLANESTATE getStatusState() const;
    void setStatusInSky(STATUSPLANEINSKY);
    void setStatusState(STATUSPLANESTATE);

    void fly();
    void sendMessage();
    void seat();
};

#endif