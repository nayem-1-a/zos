
#include "hardware.hpp"
#include "../core/platform.hpp"

#include <thread>

namespace ZOS {
namespace HAL {

HardwareInfo detectHardware() {

    HardwareInfo info{};

    info.architecture = Platform::ARCH;
    info.hostOS = Platform::OS;

    info.logicalCores =
        std::thread::hardware_concurrency();

    return info;
}

}
}
