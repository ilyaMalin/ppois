#ifndef HANGAR_HPP

#define HANGAR_HPP
#include "plane.hpp"
#include <vector>
#include <memory>

class hangar
{
private:
    std::vector<std::shared_ptr<plane>> _hangar;
    unsigned maxAmountPlane;

public:
    hangar(unsigned = 5);
    bool appendPlane(std::shared_ptr<plane>);
    bool erasePlane(unsigned int);
    void setMaxAmountPlane(unsigned);
    void repairPlane(unsigned int);
};

#endif