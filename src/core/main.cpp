
#include <iostream>
#include "hardware.hpp"

int main() {

    auto hardware = ZOS::HAL::detectHardware();

    std::cout << "\n";
    std::cout << "================================\n";
    std::cout << "          ZOS SYSTEM\n";
    std::cout << "================================\n";

    std::cout << "Version       : 0.3.0\n";
    std::cout << "Architecture  : "
              << hardware.architecture << "\n";

    std::cout << "Host OS       : "
              << hardware.hostOS << "\n";

    std::cout << "Logical Cores : "
              << hardware.logicalCores << "\n";

    std::cout << "Core Status   : Running\n";

    std::cout << "================================\n";
    std::cout << "Welcome to ZOS!\n";

    return 0;
}
