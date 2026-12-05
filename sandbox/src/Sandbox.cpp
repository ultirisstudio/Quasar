#include <quasar/Version.h>
#include <quasar/core/EntryPoint.h>

#include <iostream>
#include <string>
#include <vector>

int Quasar::RunApplication(const std::vector<std::string>& /*arguments*/)
{
    std::cout << "Quasar " << GetVersionString() << '\n';
    return 0;
}
