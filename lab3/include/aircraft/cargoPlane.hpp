#ifndef CARGOPLANE_HPP

#define CARGOPLANE_HPP
#include "exceptions.hpp"
#include <string>
#include <vector>
#include "plane.hpp"

class cargoPlane : public plane
{
private:
    size_t maxVolume;
    std::vector<std::string> cargo;
    int workload;

public:
    explicit cargoPlane(size_t = 100);
    void appendCargo(const std::string &);
    std::vector<std::string> unload();
    int getWorkload() const;
};

#endif