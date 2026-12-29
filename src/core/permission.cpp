#include "permission.hpp"

#include <algorithm>
#include <cctype>

namespace ZOS {
namespace Core {

bool PermissionBroker::validAppId(const std::string& appId) {
    if (appId.empty() || appId == "." || appId == "..") {
        return false;
    }

    return std::all_of(appId.begin(), appId.end(), [](unsigned char ch) {
        return std::isalnum(ch) || ch == '.' || ch == '_' || ch == '-';
    });
}

bool PermissionBroker::isGranted(
    const std::string& appId, Permission permission) const {
    if (!validAppId(appId)) {
        return false;
    }

    return std::any_of(grants_.begin(), grants_.end(),
                       [&appId, permission](const Grant& grant) {
                           return grant.appId == appId &&
                                  grant.permission == permission;
                       });
}

bool PermissionBroker::grant(
    const std::string& appId, Permission permission) {
    if (!validAppId(appId) || isGranted(appId, permission)) {
        return false;
    }

    grants_.push_back({appId, permission});
    return true;
}

bool PermissionBroker::revoke(
    const std::string& appId, Permission permission) {
    if (!validAppId(appId)) {
        return false;
    }

    const auto previousSize = grants_.size();
    grants_.erase(
        std::remove_if(grants_.begin(), grants_.end(),
                       [&appId, permission](const Grant& grant) {
                           return grant.appId == appId &&
                                  grant.permission == permission;
                       }),
        grants_.end());
    return grants_.size() != previousSize;
}

std::size_t PermissionBroker::grantCount(const std::string& appId) const {
    if (!validAppId(appId)) {
        return 0;
    }

    return static_cast<std::size_t>(std::count_if(
        grants_.begin(), grants_.end(),
        [&appId](const Grant& grant) { return grant.appId == appId; }));
}

const char* permissionName(Permission permission) {
    switch (permission) {
    case Permission::Camera:
        return "camera";
    case Permission::Microphone:
        return "microphone";
    case Permission::Location:
        return "location";
    case Permission::Files:
        return "files";
    case Permission::Notifications:
        return "notifications";
    case Permission::Clipboard:
        return "clipboard";
    case Permission::BackgroundActivity:
        return "background-activity";
    }
    return "unknown";
}

} // namespace Core
} // namespace ZOS
