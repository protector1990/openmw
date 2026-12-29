#ifndef GAME_SCRIPT_CONSOLEEXTENSIONS_H
#define GAME_SCRIPT_CONSOLEEXTENSIONS_H

#ifdef FASTTRAVEL_ENABLED
#include <filesystem>
#endif

namespace Compiler
{
    class Extensions;
}

namespace Interpreter
{
    class Interpreter;
}

namespace MWScript
{
    /// \brief Script functionality limited to the console
    namespace Console
    {
        void installOpcodes(Interpreter::Interpreter& interpreter);
#ifdef FASTTRAVEL_ENABLED
        void registerFastTravel(Compiler::Extensions& extensions);
        void installFastTravel(Interpreter::Interpreter& interpreter, const std::filesystem::path& userData);
#endif
    }
}

#endif
