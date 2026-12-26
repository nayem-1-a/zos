
#pragma once

namespace ZOS {
namespace HAL {

struct HardwareInfo {
    const char* architecture;
    const char* hostOS;
    unsigned int logicalCores;
};

HardwareInfo detectHardware();

}
}
