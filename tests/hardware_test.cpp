#include <iostream>
#include "hardware.hpp"

namespace {

bool require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
    }
    return condition;
}

}

int main() {
    const auto hardware = ZOS::HAL::detectHardware();
    bool passed = true;

    passed &= require(hardware.architecture != nullptr,
                      "architecture must be available");
    passed &= require(hardware.architecture[0] != '\0',
                      "architecture must not be empty");
    passed &= require(hardware.hostOS != nullptr,
                      "host OS must be available");
    passed &= require(hardware.hostOS[0] != '\0',
                      "host OS must not be empty");
    passed &= require(hardware.logicalCores >= 1,
                      "logical core count must be at least one");

    if (passed) {
        std::cout << "Hardware detection tests passed.\n";
    }
    return passed ? 0 : 1;
}
