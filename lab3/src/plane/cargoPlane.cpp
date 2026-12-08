#include "cargoPlane.hpp"

cargoPlane::cargoPlane(size_t maxVol) : maxVolume(maxVol), workload(0)
{
    cargo.reserve(maxVol);
}

void cargoPlane::appendCargo(const std::string &item)
{
    if (cargo.size() >= maxVolume)
    {
        workload = 2;
        throw baggageOverweightException("Cargo plane is full");
    }

    cargo.push_back(item);
    workload = (cargo.size() >= maxVolume) ? 2 : 1;
}

std::vector<std::string> cargoPlane::unload()
{
    std::vector<std::string> result = cargo;
    cargo.clear();
    workload = 0;
    return result;
}

int cargoPlane::getWorkload() const
{
    return workload;
}