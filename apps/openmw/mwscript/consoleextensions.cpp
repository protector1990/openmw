#include "consoleextensions.hpp"

#include <components/interpreter/interpreter.hpp>

#ifdef FASTTRAVEL_ENABLED
#include <components/compiler/extensions.hpp>
#include <components/files/conversion.hpp>
#include <components/interpreter/context.hpp>
#include <components/interpreter/opcodes.hpp>
#include <components/interpreter/runtime.hpp>

#include "../mwbase/environment.hpp"
#include "../mwbase/world.hpp"
#include "../mwmechanics/actorutil.hpp"
#include "../mwworld/cellstore.hpp"
#include "../mwworld/fasttravelloader.hpp"
#include "../mwworld/ptr.hpp"
#endif

namespace MWScript
{
    namespace Console
    {
        void installOpcodes(Interpreter::Interpreter& interpreter) {}

#ifdef FASTTRAVEL_ENABLED
        namespace
        {
            constexpr int sSetFastTravel = 0x20031;

            class OpSetFastTravel : public Interpreter::Opcode1
            {
                std::filesystem::path mFile;

            public:
                explicit OpSetFastTravel(const std::filesystem::path& userData)
                    : mFile(userData / "data" / "Personal.ftdestinations")
                {
                }

                void execute(Interpreter::Runtime& runtime, unsigned int argCount) override
                {
                    std::string name;
                    if (argCount)
                    {
                        name = runtime.getStringLiteral(runtime[0].mInteger);
                        runtime.pop();
                    }

                    const auto player = MWMechanics::getPlayer();
                    const auto* cell = player.getCell() ? player.getCell()->getCell() : nullptr;
                    if (!cell || cell->getNameId().empty())
                        return;
                    if (!cell->isExterior() || cell->getWorldSpace() != ESM::Cell::sDefaultWorldspaceId)
                        throw std::runtime_error("Fast travel destinations require a Morrowind exterior cell.");
                    if (name.find_first_not_of(" \t\r\n") == std::string::npos)
                        name = cell->getNameId();

                    auto& store = MWBase::Environment::get().getWorld()->getFastTravelStore();
                    MWWorld::FastTravelLoader(store).saveDestination(mFile, name, cell->getGridX(), cell->getGridY(),
                        player.getRefData().getPosition());
                    runtime.getContext().report("Saved " + name + " to " + Files::pathToUnicodeString(mFile));
                }
            };
        }

        void registerFastTravel(Compiler::Extensions& extensions)
        {
            extensions.registerInstruction("setfasttravel", "/S", sSetFastTravel);
        }

        void installFastTravel(Interpreter::Interpreter& interpreter, const std::filesystem::path& userData)
        {
            interpreter.installSegment3<OpSetFastTravel>(sSetFastTravel, userData);
        }
#endif
    }
}
