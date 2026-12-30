#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace ZOS {
namespace Core {

struct NotificationChannel {
    std::string appId;
    std::string id;
    std::string name;
    bool enabled = true;
};

struct Notification {
    std::size_t id;
    std::string appId;
    std::string channelId;
    std::string title;
    std::string body;
    bool dismissed = false;
};

// Portable notification policy and queue only. A platform adapter must
// integrate with the host notification service and enforce host permissions.
class NotificationHub {
public:
    bool registerChannel(const std::string& appId,
                         const std::string& channelId,
                         const std::string& name);
    bool setAppAllowed(const std::string& appId, bool allowed);
    bool setChannelEnabled(const std::string& appId,
                           const std::string& channelId, bool enabled);
    std::size_t post(const std::string& appId,
                     const std::string& channelId,
                     const std::string& title,
                     const std::string& body);
    bool dismiss(std::size_t notificationId);

    const Notification* find(std::size_t notificationId) const;
    std::vector<Notification> notifications(const std::string& appId) const;
    std::size_t channelCount(const std::string& appId) const;

private:
    struct AppPolicy {
        std::string appId;
        bool allowed = false;
    };

    static bool validId(const std::string& value);
    bool appAllowed(const std::string& appId) const;
    const NotificationChannel* findChannel(const std::string& appId,
                                           const std::string& channelId) const;

    std::vector<AppPolicy> policies_;
    std::vector<NotificationChannel> channels_;
    std::vector<Notification> notifications_;
    std::size_t nextId_ = 1;
};

} // namespace Core
} // namespace ZOS
