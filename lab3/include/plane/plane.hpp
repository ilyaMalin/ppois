#ifndef PLANE_HPP

#define PLANE_HPP
#include "exceptions.hpp"
#include <string>
#include "cabin.hpp"
#include "cockpit.hpp"
#include "data.hpp"

class plane
{
private:
    static unsigned int nextId;
    unsigned int id;
    std::string name;
    cockpit flightCockpit;
    int statusInSky;
    int statusState;
    data timeFly;

public:
    plane();
    virtual ~plane() = default;
    void setName(const std::string &);
    unsigned int getId() const;
    int getStatusInSky() const;
    int getStatusState() const;
    void setStatusInSky(int);
    void setStatusState(int);
    void fly();
    void sendMessage();
    void seat();
};

#endif