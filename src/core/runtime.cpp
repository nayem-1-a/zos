#include "runtime.hpp"

#include <algorithm>

namespace ZOS {
namespace Core {

RuntimeCapability runtimeCapability(PlatformId platform) {
    switch (platform) {
    case PlatformId::Linux:
        return {platform, true, "Native prototype available"};
    case PlatformId::Windows:
        return {platform, false, "Compatibility preview only"};
    case PlatformId::Android:
        return {platform, false, "Compatibility preview only"};
    case PlatformId::Apple:
        return {platform, false, "Research required; not available"};
    }
    return {platform, false, "Unknown"};
}

}
}
