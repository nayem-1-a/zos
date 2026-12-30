#include "focus.hpp"

#include <algorithm>
#include <cctype>

namespace ZOS {
namespace Core {

bool FocusManager::validId(const std::string& value) {
    if (value.empty() || value == "." || value == "..") return false;
    return std::all_of(value.begin(), value.end(), [](unsigned char ch) {
        return std::isalnum(ch) != 0 || ch == '.' || ch == '_' || ch == '-';
    });
}

bool FocusManager::createProfile(const std::string& id,
                                 const std::string& name,
                                 bool allowCritical) {
    if (!validId(id) || name.empty() || find(id) != nullptr) return false;
    profiles_.push_back({id, name, allowCritical, {}});
    return true;
}

bool FocusManager::allowApp(const std::string& profileId,
                            const std::string& appId, bool allowed) {
    if (!validId(appId)) return false;
    auto found = std::find_if(
        profiles_.begin(), profiles_.end(),
        [&profileId](const FocusProfile& profile) {
            return profile.id == profileId;
        });
    if (found == profiles_.end()) return false;
    const auto app = std::find(found->allowedAppIds.begin(),
                               found->allowedAppIds.end(), appId);
    if (allowed && app == found->allowedAppIds.end()) {
        found->allowedAppIds.push_back(appId);
    } else if (!allowed && app != found->allowedAppIds.end()) {
        found->allowedAppIds.erase(app);
    }
    return true;
}

bool FocusManager::activate(const std::string& profileId) {
    if (find(profileId) == nullptr) return false;
    activeProfileId_ = profileId;
    return true;
}

void FocusManager::deactivate() { activeProfileId_.clear(); }

bool FocusManager::isActive() const { return !activeProfileId_.empty(); }

bool FocusManager::shouldDeliver(const std::string& appId,
                                 bool critical) const {
    if (!isActive()) return true;
    const auto* profile = activeProfile();
    if (profile == nullptr) return true;
    if (std::find(profile->allowedAppIds.begin(),
                  profile->allowedAppIds.end(), appId) !=
        profile->allowedAppIds.end()) {
        return true;
    }
    return critical && profile->allowCritical;
}

const FocusProfile* FocusManager::find(const std::string& profileId) const {
    const auto found = std::find_if(
        profiles_.begin(), profiles_.end(),
        [&profileId](const FocusProfile& profile) {
            return profile.id == profileId;
        });
    return found == profiles_.end() ? nullptr : &*found;
}

const FocusProfile* FocusManager::activeProfile() const {
    return isActive() ? find(activeProfileId_) : nullptr;
}

std::vector<FocusProfile> FocusManager::profiles() const { return profiles_; }

} // namespace Core
} // namespace ZOS
