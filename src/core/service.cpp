#include "service.hpp"

#include <algorithm>
#include <cctype>

namespace ZOS {
namespace Core {
namespace {

bool validServiceId(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    return std::all_of(id.begin(), id.end(), [](unsigned char character) {
        return std::isalnum(character) != 0 || character == '-' ||
               character == '_' || character == '.';
    });
}

}

bool ServiceRegistry::registerService(const std::string& id,
                                      const std::string& name) {
    if (!validServiceId(id) || name.empty() || find(id) != nullptr) {
        return false;
    }
    services_.push_back({id, name, ServiceState::Registered});
    return true;
}

bool ServiceRegistry::startService(const std::string& id) {
    const auto found = std::find_if(
        services_.begin(), services_.end(),
        [&id](const ServiceInfo& service) { return service.id == id; });
    if (found == services_.end() || found->state == ServiceState::Running) {
        return false;
    }
    found->state = ServiceState::Running;
    return true;
}

bool ServiceRegistry::stopService(const std::string& id) {
    const auto found = std::find_if(
        services_.begin(), services_.end(),
        [&id](const ServiceInfo& service) { return service.id == id; });
    if (found == services_.end() || found->state != ServiceState::Running) {
        return false;
    }
    found->state = ServiceState::Stopped;
    return true;
}

const ServiceInfo* ServiceRegistry::find(const std::string& id) const {
    const auto found = std::find_if(
        services_.begin(), services_.end(),
        [&id](const ServiceInfo& service) { return service.id == id; });
    return found == services_.end() ? nullptr : &*found;
}

std::vector<ServiceInfo> ServiceRegistry::services() const {
    return services_;
}

std::size_t ServiceRegistry::size() const {
    return services_.size();
}

const char* serviceStateName(ServiceState state) {
    switch (state) {
    case ServiceState::Registered:
        return "registered";
    case ServiceState::Running:
        return "running";
    case ServiceState::Stopped:
        return "stopped";
    }
    return "unknown";
}

}
}
