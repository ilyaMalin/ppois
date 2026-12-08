#ifndef HANGAR_HPP

#define HANGAR_HPP
#include "exceptions.hpp"
#include <memory>
#include <vector>
#include "plane.hpp"

class hangar
{
private:
    std::vector<std::shared_ptr<plane>> planeStorage;
    unsigned int maxAmountPlane;

public:
    explicit hangar(unsigned int = 5);
    bool appendPlane(const std::shared_ptr<plane> &);
    bool erasePlane(unsigned int);
    void setMaxAmountPlane(unsigned int);
    void repairPlane(unsigned int);
};

#endif