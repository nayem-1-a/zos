#pragma once

#include <iosfwd>
#include "application.hpp"
#include "../hal/hardware.hpp"

namespace ZOS {
namespace Core {

class DesktopShell {
public:
    explicit DesktopShell(const ZOS::HAL::HardwareInfo& hardware);

    int run(std::istream& input, std::ostream& output);
    bool executeCommand(const std::string& command,
                        std::ostream& output);

private:
    ZOS::HAL::HardwareInfo hardware_;
    ApplicationRegistry registry_;
};

}
}
