
#include <iostream>
#include "platform.hpp"

namespace ZOS {

class SystemCore {
public:

    void start() {

        std::cout << "\n";
        std::cout << "================================\n";
        std::cout << "          ZOS CORE\n";
        std::cout << "================================\n";

        std::cout << "Version      : 0.2.0\n";
        std::cout << "Architecture : "
                  << Platform::ARCH << "\n";

        std::cout << "Host OS      : "
                  << Platform::OS << "\n";

        std::cout << "Core Status  : Running\n";

        std::cout << "================================\n";
        std::cout << "Welcome to ZOS!\n";
        std::cout << "One OS. All Apps.\n";

    }
};

}

int main() {

    ZOS::SystemCore core;

    core.start();

    return 0;
}
