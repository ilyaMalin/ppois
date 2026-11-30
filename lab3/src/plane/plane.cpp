#include "plane.hpp"

unsigned int plane::nextId = 1;

plane::plane() : id(nextId++) {}

void plane::setName(const std::string &name)
{
    this->name = name;
}

unsigned int plane::getId() const
{
    return this->id;
}

STATUSPLANEINSKY plane::getStatusInSky() const
{
    return this->statusInSky;
}

STATUSPLANESTATE plane::getStatusState() const
{
    return this->statusState;
}

void plane::setStatusInSky(STATUSPLANEINSKY status)
{
    this->statusInSky = status;
}

void plane::setStatusState(STATUSPLANESTATE status)
{
    this->statusState = status;
}

void plane::fly()
{
    this->statusInSky = STATUSPLANEINSKY::INSKY;
    this->timeFly.startTimer();
    std::cout << "Самолёт " << this->name << " ЛЕТИТ" << std::endl;
}

void plane::sendMessage()
{
    std::cout << "Time: " << this->timeFly << std::endl;
    if (this->statusInSky == STATUSPLANEINSKY::INSKY)
    {
        std::cout << "Stage: In flight" << std::endl
                  << "Flight time: " << this->timeFly.getTimeInFlying() << std::endl;
    }
    else
    {
        std::cout << "Stage: Standby" << std::endl;
    }
    std::cout << "Status: " << (this->statusState == STATUSPLANESTATE::ALLGOOD ? "Good" : "Needs repair") << std::endl;
}

void plane::seat()
{
    this->statusInSky = STATUSPLANEINSKY::WAIT;
    this->timeFly.endTimer();
    std::cout << "Самолёт " << this->name << " ПРИЗЕМЛИЛСЯ" << std::endl;
}