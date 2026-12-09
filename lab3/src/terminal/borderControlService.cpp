#include "borderControlService.hpp"

borderControlService::borderControlService(std::string stationName, passportControl passportCtrl, customsControl customsCtrl)
    : stationName(std::move(stationName)), passportCtrl(std::move(passportCtrl)), customsCtrl(std::move(customsCtrl)) {}

bool borderControlService::clearPassengerEntry(const std::string &docNumber, int monthsLeft, double valueEur, bool declare)
{
    if (!passportCtrl.verifyDocument(docNumber, monthsLeft))
    {
        return false;
    }

    return customsCtrl.inspectDeclaration(valueEur, declare);
}