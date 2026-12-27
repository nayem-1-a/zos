#pragma once

#include "application.hpp"

namespace ZOS {
namespace Core {

struct RuntimeCapability {
    PlatformId platform;
    bool available;
    const char* status;
};

RuntimeCapability runtimeCapability(PlatformId platform);

}
}
