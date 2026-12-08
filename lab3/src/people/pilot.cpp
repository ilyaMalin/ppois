#include "pilot.hpp"

pilot::pilot(std::string licenseCode, int totalHours, bool medicalValid)
    : licenseCode(std::move(licenseCode)), totalHours(totalHours), medicalValid(medicalValid) {}

bool pilot::isClearedForFlight(int requiredHours) const
{
    return medicalValid && !licenseCode.empty() && totalHours >= requiredHours;
}

void pilot::renewMedical(bool valid)
{
    medicalValid = valid;
}