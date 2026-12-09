#include "passportControl.hpp"
passportControl::passportControl(std::string boothId, bool strictMode) : boothId(std::move(boothId)), processedCount(0), strictMode(strictMode) {}
bool passportControl::verifyDocument(const std::string& docNumber, int validityMonthsLeft) const {
    if (docNumber.size() < 5) return false;
    return strictMode ? (validityMonthsLeft >= 6) : (validityMonthsLeft >= 3);
}
void passportControl::toggleStrictMode(bool enabled) { strictMode = enabled; }
