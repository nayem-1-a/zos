
#include <iostream>
#include <string>
#include <string_view>
#include "application.hpp"
#include "desktop.hpp"
#include "hardware.hpp"

namespace {
constexpr std::string_view VERSION = "0.3.0";

void printBanner(const ZOS::HAL::HardwareInfo& hardware) {
    std::cout << "\n";
    std::cout << "================================\n";
    std::cout << "          ZOS SYSTEM\n";
    std::cout << "================================\n";

    std::cout << "Version       : " << VERSION << "\n";
    std::cout << "Architecture  : "
              << hardware.architecture << "\n";

    std::cout << "Host OS       : "
              << hardware.hostOS << "\n";

    std::cout << "Logical Cores : "
              << hardware.logicalCores << "\n";

    std::cout << "Core Status   : Running\n";
    std::cout << "================================\n";
    std::cout << "Welcome to ZOS!\n";
}

void printHelp() {
    std::cout
        << "Usage: zos-core [option]\n"
        << "  --desktop    Start the interactive ZOS desktop prototype\n"
        << "  --help       Show this help message\n"
        << "  --version    Print the ZOS version\n";
}
}

int main(int argc, char* argv[]) {
    if (argc == 2) {
        const std::string_view argument = argv[1];
        if (argument == "--help" || argument == "-h") {
            printHelp();
            return 0;
        }
        if (argument == "--version" || argument == "-v") {
            std::cout << VERSION << "\n";
            return 0;
        }
        if (argument == "--desktop") {
            ZOS::Core::DesktopShell shell(ZOS::HAL::detectHardware());
            return shell.run(std::cin, std::cout);
        }
        std::cerr << "Unknown option: " << argument << "\n";
        printHelp();
        return 1;
    }
    if (argc > 2) {
        std::cerr << "Too many arguments.\n";
        printHelp();
        return 1;
    }

    const auto hardware = ZOS::HAL::detectHardware();
    printBanner(hardware);

    return 0;
}
