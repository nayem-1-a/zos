#include "desktop.hpp"

#include <iostream>
#include <sstream>
#include "runtime.hpp"

namespace ZOS {
namespace Core {

DesktopShell::DesktopShell(const ZOS::HAL::HardwareInfo& hardware)
    : hardware_(hardware), registry_() {}

void printSystemStatus(std::ostream& output,
                       const ZOS::HAL::HardwareInfo& hardware) {
    output << "ZOS Desktop Prototype 0.3.0\n";
    output << "Architecture: " << hardware.architecture << "\n";
    output << "Host OS: " << hardware.hostOS << "\n";
    output << "Logical cores: " << hardware.logicalCores << "\n";
}

int DesktopShell::run(std::istream& input, std::ostream& output) {
    output << "ZOS Desktop Prototype 0.3.0\n";
    output << "Type 'help' for commands or 'exit' to quit.\n";

    std::string command;
    while (true) {
        output << "zos> ";
        if (!std::getline(input, command)) {
            output << "\n";
            return 0;
        }
        if (!executeCommand(command, output)) {
            return 0;
        }
    }
}

bool DesktopShell::executeCommand(const std::string& command,
                                  std::ostream& output) {
    std::istringstream parser(command);
    std::string action;
    std::string argument;
    std::string extra;
    parser >> action >> argument;

    if (action.empty()) {
        return true;
    }

    const bool hasExtraArgument = static_cast<bool>(parser >> extra);
    if (action == "open" || action == "search") {
        if (argument.empty() || hasExtraArgument) {
            output << (action == "open" ? "Usage: open <app-id>\n"
                                        : "Usage: search <query>\n");
            return true;
        }
    } else if (action == "help" || action == "status" ||
               action == "apps" || action == "runtimes" ||
               action == "clear" || action == "exit" ||
               action == "quit") {
        if (!argument.empty()) {
            output << "Command does not accept arguments: " << action << "\n";
            return true;
        }
    }

    if (action == "exit" || action == "quit") {
        return false;
    }
    if (action == "help") {
        output << "Commands:\n";
        output << "  status              Show system information\n";
        output << "  apps                List registered applications\n";
        output << "  search <query>      Search application names and descriptions\n";
        output << "  runtimes            Show compatibility status\n";
        output << "  open <app-id>       Inspect an application entry\n";
        output << "  clear               Clear this shell\n";
        output << "  exit                Quit ZOS desktop\n";
        return true;
    }
    if (action == "status") {
        printSystemStatus(output, hardware_);
        return true;
    }
    if (action == "apps") {
        output << "Registered application entries (not running processes):\n";
        for (const auto& application : registry_.applications()) {
            output << "  " << application.id << " - "
                   << application.name << " ["
                   << platformName(application.platform) << "]\n";
        }
        return true;
    }
    if (action == "runtimes") {
        output << "Runtime capabilities:\n";
        const PlatformId platforms[] = {
            PlatformId::Linux,
            PlatformId::Windows,
            PlatformId::Android,
            PlatformId::IOS,
            PlatformId::MacOS
        };
        for (const auto platform : platforms) {
            const auto capability = runtimeCapability(platform);
            output << "  " << platformName(platform) << ": "
                   << capability.status << "\n";
        }
        return true;
    }
    if (action == "search") {
        const auto matches = registry_.search(argument);
        output << "Application search results for '" << argument << "':\n";
        for (const auto& application : matches) {
            output << "  " << application.id << " - " << application.name
                   << " [" << compatibilityStatusName(application.compatibility)
                   << "]\n";
        }
        if (matches.empty()) output << "  No applications found.\n";
        return true;
    }
    if (action == "open") {
        const auto* application = registry_.find(argument);
        if (application == nullptr) {
            output << "Application not found: " << argument << "\n";
            return true;
        }
        const auto capability = runtimeCapability(application->platform);
        if (!capability.available) {
            output << "Cannot launch " << application->name
                   << ": " << capability.status << "\n";
            return true;
        }
        output << "Application entry selected: " << application->name << "\n";
        output << "Launch status: not implemented (prototype metadata only).\n";
        return true;
    }
    if (action == "clear") {
        output << "\033[2J\033[H";
        return true;
    }

    output << "Unknown command: " << action << "\n";
    output << "Type 'help' for available commands.\n";
    return true;
}

}
}
