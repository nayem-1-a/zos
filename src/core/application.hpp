#pragma once

#include <string>
#include <vector>

namespace ZOS {
namespace Core {

enum class PlatformId {
    Linux,
    Windows,
    Android,
    IOS,
    MacOS
};

enum class CompatibilityStatus {
    Native,
    RuntimeSupported,
    Experimental,
    Unavailable
};

struct Application {
    std::string id;
    std::string name;
    PlatformId platform;
    std::string description;
    CompatibilityStatus compatibility = CompatibilityStatus::Unavailable;
};

class ApplicationRegistry {
public:
    ApplicationRegistry();

    std::vector<Application> applications() const;
    const Application* find(const std::string& id) const;
    std::vector<Application> search(const std::string& query) const;
    std::size_t size() const;

private:
    std::vector<Application> applications_;
};

const char* platformName(PlatformId platform);
const char* compatibilityStatusName(CompatibilityStatus status);

}
}
