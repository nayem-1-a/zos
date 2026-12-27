#include <iostream>
#include <string>
#include "hardware.hpp"

namespace {

bool require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
    }
    return condition;
}

bool isOneOf(const char* value, const char* a, const char* b,
             const char* c, const char* d) {
    const std::string actual(value);
    return actual == a || actual == b || actual == c || actual == d;
}

}

int main() {
    const auto hardware = ZOS::HAL::detectHardware();
    bool passed = true;

    passed &= require(hardware.architecture != nullptr,
                      "architecture must be available");
    passed &= require(hardware.architecture[0] != '\0',
                      "architecture must not be empty");
    passed &= require(isOneOf(hardware.architecture, "x86_64", "ARM64",
                              "x86", "Unknown"),
                      "architecture must use a documented identifier");
    passed &= require(hardware.hostOS != nullptr,
                      "host OS must be available");
    passed &= require(hardware.hostOS[0] != '\0',
                      "host OS must not be empty");
    passed &= require(isOneOf(hardware.hostOS, "Windows", "Linux",
                              "Apple", "Unknown"),
                      "host OS must use a documented identifier");
    passed &= require(hardware.logicalCores >= 1,
                      "logical core count must be at least one");

    if (passed) {
        std::cout << "Hardware detection tests passed.\n";
    }
    return passed ? 0 : 1;
}
