
#include <iostream>
#include <string>

namespace ZOS {

    class SystemCore {
    public:
        void start() {
            std::cout << "\n";
            std::cout << "================================\n";
            std::cout << "       ZOS SYSTEM CORE\n";
            std::cout << "================================\n";

            std::cout << "ZOS Version : 0.1.0\n";
            std::cout << "Architecture: x86_64\n";
            std::cout << "Core Status : Running\n";
            std::cout << "Platform    : Hybrid OS\n";

            std::cout << "================================\n";
            std::cout << "Welcome to ZOS!\n";
        }
    };

}

int main() {
    ZOS::SystemCore core;
    core.start();

    return 0;
}
