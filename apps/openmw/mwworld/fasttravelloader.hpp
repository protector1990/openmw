#ifndef OPENMW_MWWORLD_FASTTRAVELLOADER_H
#define OPENMW_MWWORLD_FASTTRAVELLOADER_H

#ifdef FASTTRAVEL_ENABLED

#include "contentloader.hpp"
#include "fasttravelstore.hpp"
#include <string>

namespace MWWorld
{

    struct FastTravelLoader : public ContentLoader
    {
        private:
            FastTravelStore& fStore;
        public:
            FastTravelLoader(FastTravelStore& store) : fStore(store) {}
            ~FastTravelLoader() override = default;

            /// Load fast travel destinations from a file.
        virtual void load(const std::filesystem::path& filepath, int& index, Loading::Listener* listener) override;
        void saveDestination(const std::filesystem::path& file, const std::string& name,
            int gridX, int gridY, const ESM::Position& position);
    };
}

#endif

#endif
