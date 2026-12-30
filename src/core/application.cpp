#include "application.hpp"

#include <algorithm>
#include <cctype>

namespace ZOS {
namespace Core {

ApplicationRegistry::ApplicationRegistry()
    : applications_{
          {"file-manager", "ZOS Files", PlatformId::Linux,
           "Browse local files and folders", CompatibilityStatus::Native},
          {"terminal", "ZOS Terminal", PlatformId::Linux,
           "Run ZOS system commands", CompatibilityStatus::Native},
          {"store", "Universal Store", PlatformId::Linux,
           "Manage applications across supported ecosystems",
           CompatibilityStatus::Native},
          {"notes", "ZOS Notes", PlatformId::Linux,
           "Create and organize simple notes", CompatibilityStatus::Native},
          {"wine-preview", "Windows Compatibility Preview",
           PlatformId::Windows,
           "Windows runtime integration is a prototype preview",
           CompatibilityStatus::Experimental},
          {"waydroid-preview", "Android Compatibility Preview",
           PlatformId::Android,
           "Android runtime integration is a prototype preview",
           CompatibilityStatus::Experimental},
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

std::vector<Application> ApplicationRegistry::search(
    const std::string& query) const {
    std::string needle = query;
    std::transform(needle.begin(), needle.end(), needle.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    std::vector<Application> matches;
    for (const auto& application : applications_) {
        std::string haystack = application.id + " " + application.name + " " +
                               application.description;
        std::transform(haystack.begin(), haystack.end(), haystack.begin(),
                       [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
        if (needle.empty() || haystack.find(needle) != std::string::npos) {
            matches.push_back(application);
        }
    }
    return matches;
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
    case PlatformId::IOS:
        return "iOS";
    case PlatformId::MacOS:
        return "macOS";
    }
    return "Unknown";
}

const char* compatibilityStatusName(CompatibilityStatus status) {
    switch (status) {
    case CompatibilityStatus::Native:
        return "native";
    case CompatibilityStatus::RuntimeSupported:
        return "runtime-supported";
    case CompatibilityStatus::Experimental:
        return "experimental";
    case CompatibilityStatus::Unavailable:
        return "unavailable";
    }
    return "unavailable";
}

}
}
