#include "plane.hpp"

unsigned int plane::nextId = 1;

plane::plane()
    : id(nextId++), name("unnamedPlane"), statusInSky(0), statusState(0) {}

void plane::setName(const std::string &newName)
{
    if (newName.empty())
    {
        throw invalidFlightDataException("Plane name cannot be empty");
    }

    name = newName;
}

unsigned int plane::getId() const
{
    return id;
}

int plane::getStatusInSky() const
{
    return statusInSky;
}

int plane::getStatusState() const
{
    return statusState;
}

void plane::setStatusInSky(int status)
{
    statusInSky = status;
}

void plane::setStatusState(int status)
{
    statusState = status;
}

void plane::fly()
{
    if (statusState != 0)
    {
        throw aircraftMaintenanceException("Plane requires maintenance");
    }

    statusInSky = 1;
    timeFly.startTimer();
}

void plane::sendMessage()
{
    if (name.empty())
    {
        throw invalidFlightDataException("No plane identifier");
    }
}

void plane::seat()
{
    flightCockpit.setCockpitSeat(0, true);
}