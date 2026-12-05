#pragma once

/// \file
/// \brief Declares the function that each application defines, which the `main()` of the engine calls.
/// \author Kurogenshi
/// \date 2026-05-12

#include <string>
#include <vector>

namespace Quasar
{
    /// @brief Runs the application. Each program that links Quasar::EntryPoint defines it once.
    /// @param arguments The arguments of the command line, without the name of the program.
    /// @return The exit code of the program, 0 when it succeeds.
    int RunApplication(const std::vector<std::string>& arguments);
}
