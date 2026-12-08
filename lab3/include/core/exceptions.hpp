#ifndef EXCEPTIONS_HPP

#define EXCEPTIONS_HPP
#include <stdexcept>
#include <string>

class airportException : public std::runtime_error
{
public:
    explicit airportException(const std::string &);
};

class flightNotFoundException : public airportException
{
public:
    explicit flightNotFoundException(const std::string &);
};

class invalidFlightDataException : public airportException
{
public:
    explicit invalidFlightDataException(const std::string &);
};

class runwayOccupiedException : public airportException
{
public:
    explicit runwayOccupiedException(const std::string &);
};

class gateUnavailableException : public airportException
{
public:
    explicit gateUnavailableException(const std::string &);
};

class passengerNotFoundException : public airportException
{
public:
    explicit passengerNotFoundException(const std::string &);
};

class seatAlreadyTakenException : public airportException
{
public:
    explicit seatAlreadyTakenException(const std::string &);
};

class baggageOverweightException : public airportException
{
public:
    explicit baggageOverweightException(const std::string &);
};

class invalidTicketException : public airportException
{
public:
    explicit invalidTicketException(const std::string &);
};

class crewUnavailableException : public airportException
{
public:
    explicit crewUnavailableException(const std::string &);
};

class aircraftMaintenanceException : public airportException
{
public:
    explicit aircraftMaintenanceException(const std::string &);
};

class fuelShortageException : public airportException
{
public:
    explicit fuelShortageException(const std::string &);
};

class weatherRestrictionException : public airportException
{
public:
    explicit weatherRestrictionException(const std::string &);
};

class securityAlertException : public airportException
{
public:
    explicit securityAlertException(const std::string &);
};

#endif
