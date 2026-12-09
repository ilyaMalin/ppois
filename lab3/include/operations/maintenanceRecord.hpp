#ifndef MAINTENANCERECORD_HPP
#define MAINTENANCERECORD_HPP

#include "exceptions.hpp"
#include <string>

class maintenanceRecord {
private:
    std::string tailNumber;
    std::string description;
    bool passed;

public:
    maintenanceRecord(std::string tailNumber, std::string description);
    void signOff(bool ok);
    bool requiresFollowUp() const;
};

#endif
