#include <iostream>
#include <sstream>
#include "application.hpp"
#include "desktop.hpp"
#include "runtime.hpp"

namespace {

bool require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
    }
    return condition;
}

}

int main() {
    ZOS::Core::ApplicationRegistry registry;
    bool passed = true;

    passed &= require(registry.size() == 6,
                      "registry should contain six prototype applications");
    passed &= require(registry.find("terminal") != nullptr,
                      "terminal application should be registered");
    passed &= require(registry.find("missing") == nullptr,
                      "unknown applications should not be found");

    const auto linux = ZOS::Core::runtimeCapability(
        ZOS::Core::PlatformId::Linux);
    passed &= require(linux.available,
                      "Linux runtime should be available");

    const ZOS::HAL::HardwareInfo hardware{"x86_64", "Linux", 4};
    ZOS::Core::DesktopShell shell(hardware);
    std::ostringstream output;

    passed &= require(shell.executeCommand("status", output),
                      "status command should keep the shell running");
    passed &= require(output.str().find("Logical cores: 4") !=
                          std::string::npos,
                      "status should report hardware information");

    output.str("");
    output.clear();
    passed &= require(shell.executeCommand("open terminal", output),
                      "open terminal should keep the shell running");
    passed &= require(output.str().find("Opened ZOS Terminal") !=
                          std::string::npos,
                      "Linux applications should open");

    if (passed) {
        std::cout << "ZOS core tests passed.\n";
    }
    return passed ? 0 : 1;
}
