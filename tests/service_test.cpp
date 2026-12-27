#include <iostream>
#include "service.hpp"

namespace {

bool require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
    }
    return condition;
}

}

int main() {
    ZOS::Core::ServiceRegistry registry;
    bool passed = true;

    passed &= require(registry.size() == 0,
                      "service registry should start empty");
    passed &= require(!registry.startService("missing"),
                      "unknown services must not start");
    passed &= require(registry.registerService("storage", "Storage Service"),
                      "valid service should register");
    passed &= require(!registry.registerService("storage", "Duplicate"),
                      "duplicate service IDs must be rejected");
    passed &= require(!registry.registerService("../unsafe", "Invalid"),
                      "invalid service IDs must be rejected");
    passed &= require(!registry.registerService("empty-name", ""),
                      "empty service names must be rejected");

    const auto* registered = registry.find("storage");
    passed &= require(registered != nullptr &&
                          registered->state == ZOS::Core::ServiceState::Registered,
                      "new service should be registered but not running");
    passed &= require(registry.startService("storage"),
                      "registered service should transition to running");
    passed &= require(!registry.startService("storage"),
                      "already-running service must not start twice");
    passed &= require(registry.find("storage")->state ==
                          ZOS::Core::ServiceState::Running,
                      "service state should report running");
    passed &= require(registry.stopService("storage"),
                      "running service should stop");
    passed &= require(!registry.stopService("storage"),
                      "stopped service must not stop twice");
    passed &= require(std::string(ZOS::Core::serviceStateName(
                          ZOS::Core::ServiceState::Stopped)) == "stopped",
                      "state names should be stable");

    if (passed) {
        std::cout << "ZOS service tests passed.\n";
    }
    return passed ? 0 : 1;
}
