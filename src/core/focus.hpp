#pragma once

#include <string>
#include <vector>

namespace ZOS {
namespace Core {

struct FocusProfile {
    std::string id;
    std::string name;
    bool allowCritical = true;
    std::vector<std::string> allowedAppIds;
};

class FocusManager {
public:
    bool createProfile(const std::string& id, const std::string& name,
                       bool allowCritical = true);
    bool allowApp(const std::string& profileId, const std::string& appId,
                  bool allowed = true);
    bool activate(const std::string& profileId);
    void deactivate();

    bool isActive() const;
    bool shouldDeliver(const std::string& appId, bool critical = false) const;
    const FocusProfile* find(const std::string& profileId) const;
    const FocusProfile* activeProfile() const;
    std::vector<FocusProfile> profiles() const;

private:
    static bool validId(const std::string& value);
    std::vector<FocusProfile> profiles_;
    std::string activeProfileId_;
};

} // namespace Core
} // namespace ZOS
