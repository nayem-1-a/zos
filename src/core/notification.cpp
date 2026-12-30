#include "notification.hpp"

#include <algorithm>
#include <cctype>
#include <iterator>

namespace ZOS {
namespace Core {

bool NotificationHub::validId(const std::string& value) {
    if (value.empty() || value == "." || value == "..") {
        return false;
    }
    return std::all_of(value.begin(), value.end(), [](unsigned char ch) {
        return std::isalnum(ch) != 0 || ch == '.' || ch == '_' || ch == '-';
    });
}

bool NotificationHub::appAllowed(const std::string& appId) const {
    const auto found = std::find_if(
        policies_.begin(), policies_.end(),
        [&appId](const AppPolicy& policy) { return policy.appId == appId; });
    return found != policies_.end() && found->allowed;
}

const NotificationChannel* NotificationHub::findChannel(
    const std::string& appId, const std::string& channelId) const {
    const auto found = std::find_if(
        channels_.begin(), channels_.end(),
        [&appId, &channelId](const NotificationChannel& channel) {
            return channel.appId == appId && channel.id == channelId;
        });
    return found == channels_.end() ? nullptr : &*found;
}

bool NotificationHub::registerChannel(const std::string& appId,
                                      const std::string& channelId,
                                      const std::string& name) {
    if (!validId(appId) || !validId(channelId) || name.empty() ||
        findChannel(appId, channelId) != nullptr) {
        return false;
    }
    channels_.push_back({appId, channelId, name, true});
    return true;
}

bool NotificationHub::setAppAllowed(const std::string& appId, bool allowed) {
    if (!validId(appId)) {
        return false;
    }
    const auto found = std::find_if(
        policies_.begin(), policies_.end(),
        [&appId](const AppPolicy& policy) { return policy.appId == appId; });
    if (found == policies_.end()) {
        policies_.push_back({appId, allowed});
    } else {
        found->allowed = allowed;
    }
    return true;
}

bool NotificationHub::setChannelEnabled(const std::string& appId,
                                        const std::string& channelId,
                                        bool enabled) {
    if (!validId(appId) || !validId(channelId)) {
        return false;
    }
    const auto found = std::find_if(
        channels_.begin(), channels_.end(),
        [&appId, &channelId](const NotificationChannel& channel) {
            return channel.appId == appId && channel.id == channelId;
        });
    if (found == channels_.end()) {
        return false;
    }
    found->enabled = enabled;
    return true;
}

std::size_t NotificationHub::post(const std::string& appId,
                                  const std::string& channelId,
                                  const std::string& title,
                                  const std::string& body) {
    if (!validId(appId) || !validId(channelId) || title.empty() ||
        !appAllowed(appId)) {
        return 0;
    }
    const auto* channel = findChannel(appId, channelId);
    if (channel == nullptr || !channel->enabled) {
        return 0;
    }
    const auto id = nextId_++;
    notifications_.push_back({id, appId, channelId, title, body, false});
    return id;
}

bool NotificationHub::dismiss(std::size_t notificationId) {
    const auto found = std::find_if(
        notifications_.begin(), notifications_.end(),
        [notificationId](const Notification& item) {
            return item.id == notificationId;
        });
    if (found == notifications_.end() || found->dismissed) {
        return false;
    }
    found->dismissed = true;
    return true;
}

const Notification* NotificationHub::find(std::size_t notificationId) const {
    const auto found = std::find_if(
        notifications_.begin(), notifications_.end(),
        [notificationId](const Notification& item) {
            return item.id == notificationId;
        });
    return found == notifications_.end() ? nullptr : &*found;
}

std::vector<Notification> NotificationHub::notifications(
    const std::string& appId) const {
    std::vector<Notification> result;
    if (!validId(appId)) {
        return result;
    }
    std::copy_if(notifications_.begin(), notifications_.end(),
                 std::back_inserter(result),
                 [&appId](const Notification& item) {
                     return item.appId == appId;
                 });
    return result;
}

std::size_t NotificationHub::channelCount(const std::string& appId) const {
    return static_cast<std::size_t>(std::count_if(
        channels_.begin(), channels_.end(),
        [&appId](const NotificationChannel& channel) {
            return channel.appId == appId;
        }));
}

} // namespace Core
} // namespace ZOS
