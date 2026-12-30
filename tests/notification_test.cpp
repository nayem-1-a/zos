#include <iostream>
#include <string>

#include "notification.hpp"

namespace {
bool require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
    }
    return condition;
}
}

int main() {
    ZOS::Core::NotificationHub hub;
    bool passed = true;

    passed &= require(hub.registerChannel("org.zos.mail", "messages", "Messages"),
                      "valid channel should register");
    passed &= require(!hub.registerChannel("org.zos.mail", "messages", "Duplicate"),
                      "duplicate channel should be rejected");
    passed &= require(!hub.registerChannel("../bad", "updates", "Invalid"),
                      "invalid app IDs should be rejected");
    passed &= require(hub.channelCount("org.zos.mail") == 1,
                      "channel count should be app-scoped");
    passed &= require(hub.post("org.zos.mail", "messages", "Hello", "Body") == 0,
                      "notifications must be denied until app permission is granted");
    passed &= require(hub.setAppAllowed("org.zos.mail", true),
                      "app notification permission should be configurable");
    const auto first = hub.post("org.zos.mail", "messages", "Hello", "Body");
    passed &= require(first != 0, "allowed app can post to enabled channel");
    passed &= require(hub.find(first) != nullptr &&
                          hub.find(first)->title == "Hello",
                      "posted notification should be retrievable");
    passed &= require(hub.setChannelEnabled("org.zos.mail", "messages", false),
                      "channel can be disabled");
    passed &= require(hub.post("org.zos.mail", "messages", "Muted", "Body") == 0,
                      "disabled channel must reject notifications");
    passed &= require(hub.setChannelEnabled("org.zos.mail", "messages", true),
                      "channel can be re-enabled");
    const auto second = hub.post("org.zos.mail", "messages", "Again", "Body");
    passed &= require(second != 0 && second != first,
                      "notification IDs should be unique");
    passed &= require(hub.notifications("org.zos.mail").size() == 2,
                      "notification listing should be app-scoped");
    passed &= require(hub.notifications("org.zos.calendar").empty(),
                      "apps must not see another app's notifications");
    passed &= require(hub.dismiss(first), "notification should be dismissible");
    passed &= require(hub.find(first)->dismissed,
                      "dismissed state should be visible");
    passed &= require(!hub.dismiss(first), "duplicate dismissal should be rejected");
    passed &= require(hub.setAppAllowed("org.zos.mail", false),
                      "app permission can be revoked");
    passed &= require(hub.post("org.zos.mail", "messages", "Blocked", "Body") == 0,
                      "revoked app must no longer post");
    if (passed) {
        std::cout << "ZOS notification tests passed.\n";
    }
    return passed ? 0 : 1;
}
