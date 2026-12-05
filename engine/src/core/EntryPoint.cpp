#include <quasar/core/EntryPoint.h>

#include <cstddef>
#include <span>
#include <string>
#include <vector>

int main(int argc, char** argv)
{
    const std::span<char*> commandLine(argv, static_cast<std::size_t>(argc));
    std::vector<std::string> arguments;
    for (const char* argument : commandLine.subspan(commandLine.empty() ? 0 : 1))
    {
        arguments.emplace_back(argument);
    }
    return Quasar::RunApplication(arguments);
}
