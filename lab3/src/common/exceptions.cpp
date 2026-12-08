#include "exceptions.hpp"

airportException::airportException(const std::string &message) : std::runtime_error(message) {}
flightNotFoundException::flightNotFoundException(const std::string &message) : airportException(message) {}
invalidFlightDataException::invalidFlightDataException(const std::string &message) : airportException(message) {}
runwayOccupiedException::runwayOccupiedException(const std::string &message) : airportException(message) {}
gateUnavailableException::gateUnavailableException(const std::string &message) : airportException(message) {}
passengerNotFoundException::passengerNotFoundException(const std::string &message) : airportException(message) {}
seatAlreadyTakenException::seatAlreadyTakenException(const std::string &message) : airportException(message) {}
baggageOverweightException::baggageOverweightException(const std::string &message) : airportException(message) {}
invalidTicketException::invalidTicketException(const std::string &message) : airportException(message) {}
crewUnavailableException::crewUnavailableException(const std::string &message) : airportException(message) {}
aircraftMaintenanceException::aircraftMaintenanceException(const std::string &message) : airportException(message) {}
fuelShortageException::fuelShortageException(const std::string &message) : airportException(message) {}
weatherRestrictionException::weatherRestrictionException(const std::string &message) : airportException(message) {}
securityAlertException::securityAlertException(const std::string &message) : airportException(message) {}