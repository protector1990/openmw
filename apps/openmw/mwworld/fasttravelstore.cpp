#ifdef FASTTRAVEL_ENABLED

#include "fasttravelstore.hpp"

void MWWorld::FastTravelStore::addDestination(const std::string& name, const ESM::Position& position)
{
    ftravelDestinationsByName[name] = position;
}
void MWWorld::FastTravelStore::addDestination(const ESM::RefId& cellId, const ESM::Position& position)
{
    ftravelDestinationsByCell[cellId] = position;
}
ESM::Position* MWWorld::FastTravelStore::getDestination(const std::string& name) const
{
    auto it = ftravelDestinationsByName.find(name);
    if (it != ftravelDestinationsByName.end())
        return const_cast<ESM::Position*>(&it->second);
    return nullptr;
}
ESM::Position* MWWorld::FastTravelStore::getDestination(const ESM::RefId& cellId) const
{
    auto it = ftravelDestinationsByCell.find(cellId);
    if (it != ftravelDestinationsByCell.end())
        return const_cast<ESM::Position*>(&it->second);
    return nullptr;
}

#endif
