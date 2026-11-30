#include "cargoPlane.hpp"

cargoPlane::cargoPlane(size_t maxVoluem) : maxVolume(maxVoluem)
{
    this->cargo.reserve(maxVoluem);
}

void cargoPlane::appendCargo(const std::string &cargo)
{
    if (this->cargo.size() < this->maxVolume)
    {
        this->cargo.push_back(cargo);
    }

    if (this->cargo.size() >= this->maxVolume)
    {
        this->workload = WORKLOAD::FULL;
    }
}

std::vector<std::string> cargoPlane::unload()
{
    std::vector<std::string> cargo = this->cargo;
    this->cargo.clear();
    this->workload = WORKLOAD::EMPTY;
    return cargo;
}

WORKLOAD cargoPlane::getWorkload() const
{
    return this->workload;
}