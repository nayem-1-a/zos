#include <iostream>
#include "focus.hpp"

namespace {
bool require(bool condition, const char* message) {
    if (!condition) std::cerr << "FAIL: " << message << "\n";
    return condition;
}
}

int main() {
    using namespace ZOS::Core;
    FocusManager focus;
    bool passed = true;

    passed &= require(!focus.isActive(), "focus should start inactive");
    passed &= require(focus.shouldDeliver("org.zos.mail"),
                      "notifications should pass when focus is inactive");
    passed &= require(focus.createProfile("study", "Study"),
                      "valid focus profile should be created");
    passed &= require(!focus.createProfile("study", "Duplicate"),
                      "duplicate focus profile should be rejected");
    passed &= require(!focus.createProfile("../bad", "Invalid"),
                      "invalid focus ID should be rejected");
    passed &= require(focus.allowApp("study", "org.zos.calendar"),
                      "app should be allowlisted");
    passed &= require(!focus.allowApp("missing", "org.zos.mail"),
                      "unknown profile should reject allowlist changes");
    passed &= require(focus.activate("study") && focus.isActive(),
                      "profile should activate");
    passed &= require(focus.shouldDeliver("org.zos.calendar"),
                      "allowlisted app should pass focus");
    passed &= require(!focus.shouldDeliver("org.zos.mail"),
                      "ordinary app should be suppressed during focus");
    passed &= require(focus.shouldDeliver("org.zos.alarm", true),
                      "critical notifications pass when profile permits");
    passed &= require(focus.createProfile("quiet", "Quiet", false),
                      "strict focus profile should be created");
    passed &= require(focus.activate("quiet"), "second profile should activate");
    passed &= require(!focus.shouldDeliver("org.zos.alarm", true),
                      "critical notifications can be suppressed by policy");
    focus.deactivate();
    passed &= require(!focus.isActive() && focus.shouldDeliver("org.zos.mail"),
                      "deactivation should restore normal delivery");
    passed &= require(focus.profiles().size() == 2,
                      "profile listing should include all profiles");
    if (passed) std::cout << "ZOS focus tests passed.\n";
    return passed ? 0 : 1;
}
