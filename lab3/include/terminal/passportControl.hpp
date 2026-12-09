#ifndef PASSPORTCONTROL_HPP
#define PASSPORTCONTROL_HPP

#include "exceptions.hpp"
#include <string>

class passportControl {
private:
    std::string boothId;
    int processedCount;
    bool strictMode;

public:
    passportControl(std::string boothId, bool strictMode = false);
    bool verifyDocument(const std::string& docNumber, int validityMonthsLeft) const;
    void toggleStrictMode(bool enabled);
};

#endif
