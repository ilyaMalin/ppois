#include "flightAttendant.hpp"

flightAttendant::flightAttendant(std::string badgeId, std::string language, bool safetyCertified)
    : badgeId(std::move(badgeId)), language(std::move(language)), safetyCertified(safetyCertified) {}

bool flightAttendant::canServeFlight(const std::string &requiredLang) const
{
    return safetyCertified && (language == requiredLang || requiredLang == "EN");
}

void flightAttendant::updateCertification(bool certified)
{
    safetyCertified = certified;
}