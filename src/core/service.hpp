#pragma once

#include <string>
#include <vector>

namespace ZOS {
namespace Core {

enum class ServiceState {
    Registered,
    Running,
    Stopped
};

struct ServiceInfo {
    std::string id;
    std::string name;
    ServiceState state;
};

class ServiceRegistry {
public:
    // Registers metadata only; it does not execute a host process.
    bool registerService(const std::string& id, const std::string& name);
    bool startService(const std::string& id);
    bool stopService(const std::string& id);

    const ServiceInfo* find(const std::string& id) const;
    std::vector<ServiceInfo> services() const;
    std::size_t size() const;

private:
    std::vector<ServiceInfo> services_;
};

const char* serviceStateName(ServiceState state);

}
}
