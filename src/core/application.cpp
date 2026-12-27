#include "application.hpp"

#include <algorithm>

namespace ZOS {
namespace Core {

ApplicationRegistry::ApplicationRegistry()
    : applications_{
          {"file-manager", "ZOS Files", PlatformId::Linux,
           "Browse local files and folders"},
          {"terminal", "ZOS Terminal", PlatformId::Linux,
           "Run ZOS system commands"},
          {"store", "Universal Store", PlatformId::Linux,
           "Manage applications across supported ecosystems"},
          {"notes", "ZOS Notes", PlatformId::Linux,
           "Create and organize simple notes"},
          {"wine-preview", "Windows Compatibility Preview",
           PlatformId::Windows,
           "Windows runtime integration is a prototype preview"},
          {"waydroid-preview", "Android Compatibility Preview",
           PlatformId::Android,
           "Android runtime integration is a prototype preview"},
      } {}

std::vector<Application> ApplicationRegistry::applications() const {
    return applications_;
}

const Application* ApplicationRegistry::find(const std::string& id) const {
    const auto result = std::find_if(
        applications_.begin(), applications_.end(),
        [&id](const Application& application) {
            return application.id == id;
        });
    return result == applications_.end() ? nullptr : &*result;
}

std::size_t ApplicationRegistry::size() const {
    return applications_.size();
}

const char* platformName(PlatformId platform) {
    switch (platform) {
    case PlatformId::Linux:
        return "Linux";
    case PlatformId::Windows:
        return "Windows";
    case PlatformId::Android:
        return "Android";
    case PlatformId::Apple:
        return "Apple";
    }
    return "Unknown";
}

}
}
