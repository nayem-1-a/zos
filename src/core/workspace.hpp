#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace ZOS {
namespace Core {

struct Workspace {
    std::size_t id;
    std::string name;
    std::vector<std::string> appIds;
};

class WorkspaceManager {
public:
    WorkspaceManager();

    std::size_t create(const std::string& name);
    bool rename(std::size_t id, const std::string& name);
    bool remove(std::size_t id);
    bool activate(std::size_t id);
    bool moveApp(const std::string& appId, std::size_t workspaceId);
    bool removeApp(const std::string& appId);

    std::size_t activeId() const;
    const Workspace* active() const;
    const Workspace* find(std::size_t id) const;
    std::vector<Workspace> workspaces() const;
    std::size_t size() const;

private:
    static bool validName(const std::string& name);
    static bool validAppId(const std::string& appId);
    std::vector<Workspace> workspaces_;
    std::size_t activeId_ = 1;
    std::size_t nextId_ = 2;
};

} // namespace Core
} // namespace ZOS
