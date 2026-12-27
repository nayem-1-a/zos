#pragma once

#include <string>
#include <vector>

namespace ZOS {
namespace Core {

enum class PlatformId {
    Linux,
    Windows,
    Android,
    Apple
};

struct Application {
    std::string id;
    std::string name;
    PlatformId platform;
    std::string description;
};

class ApplicationRegistry {
public:
    ApplicationRegistry();

    std::vector<Application> applications() const;
    const Application* find(const std::string& id) const;
    std::size_t size() const;

private:
    std::vector<Application> applications_;
};

const char* platformName(PlatformId platform);

}
}
