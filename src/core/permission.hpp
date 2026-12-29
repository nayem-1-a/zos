#pragma once

#include <string>
#include <vector>

namespace ZOS {
namespace Core {

enum class Permission {
    Camera,
    Microphone,
    Location,
    Files,
    Notifications,
    Clipboard,
    BackgroundActivity
};

// In-memory policy model only. Host OS enforcement must be supplied by a
// platform adapter; this class never grants native OS privileges by itself.
class PermissionBroker {
public:
    // Sensitive permissions are denied unless explicitly granted.
    bool isGranted(const std::string& appId, Permission permission) const;
    bool grant(const std::string& appId, Permission permission);
    bool revoke(const std::string& appId, Permission permission);

    std::size_t grantCount(const std::string& appId) const;

private:
    struct Grant {
        std::string appId;
        Permission permission;
    };

    static bool validAppId(const std::string& appId);
    std::vector<Grant> grants_;
};

const char* permissionName(Permission permission);

} // namespace Core
} // namespace ZOS
