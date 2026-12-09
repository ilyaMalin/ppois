#include "lostAndFound.hpp"
#include <algorithm>
lostAndFound::lostAndFound(std::string officeCode) : officeCode(std::move(officeCode)) {}
void lostAndFound::registerLostItem(const std::string& description) {
    if (!description.empty()) storedItems.push_back(description);
}
bool lostAndFound::claimItem(const std::string& description) {
    auto it = std::find(storedItems.begin(), storedItems.end(), description);
    if (it == storedItems.end()) return false;
    storedItems.erase(it);
    return true;
}
