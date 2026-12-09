#ifndef LOSTANDFOUND_HPP
#define LOSTANDFOUND_HPP

#include "exceptions.hpp"
#include <string>
#include <vector>

class lostAndFound {
private:
    std::string officeCode;
    std::vector<std::string> storedItems;

public:
    explicit lostAndFound(std::string officeCode);
    void registerLostItem(const std::string& description);
    bool claimItem(const std::string& description);
};

#endif
