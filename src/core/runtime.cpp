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
    case PlatformId::IOS:
        return {platform, false, "Apple mobile compatibility is not available"};
    case PlatformId::MacOS:
        return {platform, false, "Apple desktop compatibility is not available"};
    }
    return {platform, false, "Unknown"};
}

}
}
