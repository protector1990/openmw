#include <string>
#ifdef FASTTRAVEL_ENABLED

#include "fasttravelloader.hpp"
#include <components/debug/debuglog.hpp>
#include <components/esm/position.hpp>
#include <components/loadinglistener/loadinglistener.hpp>
#include <fstream>
#include <iterator>
#include <limits>
#include <yaml-cpp/yaml.h>

void MWWorld::FastTravelLoader::load(const std::filesystem::path& filepath, int& index, Loading::Listener* listener)
{
    listener->setLabel("Loading fast travel destinations");
    std::ifstream file(filepath);

    auto root = YAML::Load(file);
    auto destinations = root["destinations"];
    if (!destinations || !destinations.IsSequence())
    {
        listener->setProgress(1.0f);
        Log(Debug::Warning) << "Fast travel destinations file is empty or invalid: " << filepath.string();
        return;
    }

    listener->setProgressRange(destinations.size());

    for (const auto& destination : destinations)
    {
        if (!destination || !destination.IsMap())
        {
            Log(Debug::Warning) << "Fast travel destination is empty, skipping";
            listener->increaseProgress();
            continue;
        }
        auto name = destination["name"];
        auto gridX = destination["gridX"];
        auto gridY = destination["gridY"];

        if (!name && (!gridX || !gridY))
        {
            Log(Debug::Warning) << "Fast travel destination is missing name and grid coordinates, skipping";
            listener->increaseProgress();
            continue;
        }

        auto positionN = destination["position"];
        auto rotationN = destination["rotation"];

        if (!positionN || !positionN.IsSequence() || positionN.size() != 3 || !rotationN || !rotationN.IsSequence()
            || rotationN.size() != 3)
        {
            Log(Debug::Warning) << "Fast travel destination is missing position or rotation, skipping";
            listener->increaseProgress();
            continue;
        }

        ESM::Position position({ positionN[0].as<float>(), positionN[1].as<float>(), positionN[2].as<float>() },
            { rotationN[0].as<float>(), rotationN[1].as<float>(), rotationN[2].as<float>() });

        if (name)
        {
            fStore.addDestination(name.as<std::string>(), position);
        }
        if (gridX && gridY)
        {
            fStore.addDestination(ESM::RefId::esm3ExteriorCell(gridX.as<int>(), gridY.as<int>()), position);
        }
        listener->increaseProgress();
    }
}

void MWWorld::FastTravelLoader::saveDestination(const std::filesystem::path& file,
    const std::string& name, int gridX, int gridY, const ESM::Position& position)
{
    std::filesystem::create_directories(file.parent_path());
    std::string contents = "destinations:\n";
    std::size_t count = 0;
    if (std::filesystem::exists(file))
    {
        std::ifstream input(file, std::ios::binary);
        if (!input)
            throw std::runtime_error("Cannot read fast travel destinations.");
        contents.assign(std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>());
        const auto documents = YAML::LoadAll(contents);
        if (documents.size() != 1 || !documents.front()["destinations"].IsSequence())
            throw std::runtime_error("Expected a single YAML document with a destinations list.");
        count = documents.front()["destinations"].size();
        if (contents.back() != '\n')
            contents += '\n';
    }

    // Append a complete entry so comments and previous entries survive. The last matching key wins.
    YAML::Emitter entry;
    entry.SetFloatPrecision(std::numeric_limits<float>::max_digits10);
    entry << YAML::Flow << YAML::BeginMap;
    entry << YAML::Key << "name" << YAML::Value << YAML::DoubleQuoted << name;
    entry << YAML::Key << "gridX" << YAML::Value << gridX << YAML::Key << "gridY" << YAML::Value << gridY;
    entry << YAML::Key << "position" << YAML::Value << YAML::Flow << YAML::BeginSeq;
    for (float value : position.pos)
        entry << value;
    entry << YAML::EndSeq << YAML::Key << "rotation" << YAML::Value << YAML::Flow << YAML::BeginSeq;
    for (float value : position.rot)
        entry << value;
    entry << YAML::EndSeq << YAML::EndMap;
    if (!entry.good())
        throw std::runtime_error(entry.GetLastError());
    contents += "  - ";
    contents += entry.c_str();
    contents += '\n';
    const auto updated = YAML::LoadAll(contents);
    if (updated.size() != 1 || updated.front()["destinations"].size() != count + 1)
        throw std::runtime_error("Cannot append to this YAML layout.");

    auto temp = file;
    temp += ".tmp";
    {
        std::ofstream out;
        out.exceptions(std::ios::badbit | std::ios::failbit);
        out.open(temp, std::ios::binary);
        out << contents;
        out.close();
    }
    std::filesystem::rename(temp, file);

    fStore.addDestination(name, position);
    fStore.addDestination(ESM::RefId::esm3ExteriorCell(gridX, gridY), position);
}

#endif
