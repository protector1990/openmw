#ifndef OPENMW_MWWORLD_FASTTRAVELSTORE_H
#define OPENMW_MWWORLD_FASTTRAVELSTORE_H

#ifdef FASTTRAVEL_ENABLED

#include <components/esm/position.hpp>
#include <components/esm/refid.hpp>
#include <unordered_map>

namespace MWWorld
{
    class FastTravelStore
    {
        friend struct FastTravelLoader; // This allows only FastTravelLoader to call private addDestination methods
    private:
        std::unordered_map<std::string, ESM::Position> ftravelDestinationsByName;
        std::unordered_map<ESM::RefId, ESM::Position> ftravelDestinationsByCell;
        void addDestination(const std::string& name, const ESM::Position& position);
        void addDestination(const ESM::RefId& cellId, const ESM::Position& position);

    public:
        FastTravelStore() {}
        ESM::Position* getDestination(const std::string& name) const;
        ESM::Position* getDestination(const ESM::RefId& cellId) const;
    };
}

#endif
#endif
