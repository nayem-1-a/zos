#include <iostream>
#include <sstream>
#include <string>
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
    passed &= require(registry.search("terminal").size() == 1,
                      "launcher search should find app names and IDs");
    passed &= require(registry.search("FILES").size() == 1,
                      "launcher search should be case-insensitive");
    passed &= require(registry.search("compatibility").size() == 2,
                      "launcher search should include app descriptions");
    passed &= require(registry.search("").size() == registry.size(),
                      "empty search should return the full app catalogue");
    passed &= require(registry.search("no-such-app").empty(),
                      "unmatched search should return no applications");
    passed &= require(
        registry.find("terminal")->compatibility ==
            ZOS::Core::CompatibilityStatus::Native,
        "native Linux apps should be labelled native");
    passed &= require(
        registry.find("wine-preview")->compatibility ==
            ZOS::Core::CompatibilityStatus::Experimental,
        "unverified Windows integration must be labelled experimental");
    passed &= require(
        std::string(ZOS::Core::compatibilityStatusName(
            ZOS::Core::CompatibilityStatus::RuntimeSupported)) ==
            "runtime-supported",
        "compatibility status labels should be stable");

    const auto linux = ZOS::Core::runtimeCapability(
        ZOS::Core::PlatformId::Linux);
    passed &= require(linux.available,
                      "Linux runtime should be available");

    const auto windows = ZOS::Core::runtimeCapability(
        ZOS::Core::PlatformId::Windows);
    passed &= require(!windows.available,
                      "Windows compatibility must remain unavailable");
    const auto android = ZOS::Core::runtimeCapability(
        ZOS::Core::PlatformId::Android);
    passed &= require(!android.available,
                      "Android host compatibility must remain experimental");
    const auto ios = ZOS::Core::runtimeCapability(
        ZOS::Core::PlatformId::IOS);
    passed &= require(!ios.available && std::string(ZOS::Core::platformName(
                          ZOS::Core::PlatformId::IOS)) == "iOS",
                      "iOS must have a distinct unavailable platform label");
    const auto macos = ZOS::Core::runtimeCapability(
        ZOS::Core::PlatformId::MacOS);
    passed &= require(!macos.available && std::string(ZOS::Core::platformName(
                          ZOS::Core::PlatformId::MacOS)) == "macOS",
                      "macOS must have a distinct unavailable platform label");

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
    passed &= require(shell.executeCommand("status unexpected", output),
                      "invalid status arguments should not exit the shell");
    passed &= require(output.str().find("does not accept arguments") !=
                          std::string::npos,
                      "commands without parameters should reject extra arguments");

    output.str("");
    output.clear();
    passed &= require(shell.executeCommand("search terminal", output),
                      "search command should keep the shell running");
    passed &= require(output.str().find("ZOS Terminal") != std::string::npos,
                      "search command should display matching applications");

    output.str("");
    output.clear();
    passed &= require(shell.executeCommand("search unknown", output),
                      "unmatched search should keep the shell running");
    passed &= require(output.str().find("No applications found") != std::string::npos,
                      "search should clearly report no matches");

    output.str("");
    output.clear();
    passed &= require(shell.executeCommand("open terminal extra", output),
                      "invalid open arguments should not exit the shell");
    passed &= require(output.str().find("Usage: open <app-id>") !=
                          std::string::npos,
                      "open should reject extra arguments");

    output.str("");
    output.clear();
    passed &= require(shell.executeCommand("open terminal", output),
                      "open command should keep the shell running");
    passed &= require(output.str().find("Application entry selected: ZOS Terminal") !=
                          std::string::npos,
                      "open should identify the selected application entry");
    passed &= require(output.str().find("not implemented") !=
                          std::string::npos,
                      "prototype must not claim to launch a real process");

    output.str("");
    output.clear();
    shell.executeCommand("open wine-preview", output);
    passed &= require(output.str().find("Cannot launch") !=
                          std::string::npos,
                      "unavailable platform apps must not be launched");

    if (passed) {
        std::cout << "ZOS core tests passed.\n";
    }
    return passed ? 0 : 1;
}
