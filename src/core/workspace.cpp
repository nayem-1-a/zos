#include "workspace.hpp"

#include <algorithm>
#include <cctype>

namespace ZOS {
namespace Core {

WorkspaceManager::WorkspaceManager() {
    workspaces_.push_back({1, "Workspace 1", {}});
}

bool WorkspaceManager::validName(const std::string& name) {
    return !name.empty() && name.size() <= 64 &&
           std::any_of(name.begin(), name.end(), [](unsigned char ch) {
               return std::isalnum(ch) != 0;
           });
}

bool WorkspaceManager::validAppId(const std::string& appId) {
    if (appId.empty() || appId == "." || appId == "..") return false;
    return std::all_of(appId.begin(), appId.end(), [](unsigned char ch) {
        return std::isalnum(ch) != 0 || ch == '.' || ch == '_' || ch == '-';
    });
}

std::size_t WorkspaceManager::create(const std::string& name) {
    if (!validName(name) ||
        std::any_of(workspaces_.begin(), workspaces_.end(),
                    [&name](const Workspace& item) { return item.name == name; })) {
        return 0;
    }
    const auto id = nextId_++;
    workspaces_.push_back({id, name, {}});
    return id;
}

bool WorkspaceManager::rename(std::size_t id, const std::string& name) {
    if (!validName(name)) return false;
    const auto found = std::find_if(
        workspaces_.begin(), workspaces_.end(),
        [id](const Workspace& item) { return item.id == id; });
    if (found == workspaces_.end() ||
        std::any_of(workspaces_.begin(), workspaces_.end(),
                    [id, &name](const Workspace& item) {
                        return item.id != id && item.name == name;
                    })) {
        return false;
    }
    found->name = name;
    return true;
}

bool WorkspaceManager::remove(std::size_t id) {
    if (workspaces_.size() <= 1 || id == activeId_) return false;
    const auto found = std::find_if(
        workspaces_.begin(), workspaces_.end(),
        [id](const Workspace& item) { return item.id == id; });
    if (found == workspaces_.end()) return false;
    workspaces_.erase(found);
    return true;
}

bool WorkspaceManager::activate(std::size_t id) {
    if (find(id) == nullptr) return false;
    activeId_ = id;
    return true;
}

bool WorkspaceManager::moveApp(const std::string& appId,
                               std::size_t workspaceId) {
    if (!validAppId(appId) || find(workspaceId) == nullptr) return false;
    for (auto& workspace : workspaces_) {
        workspace.appIds.erase(
            std::remove(workspace.appIds.begin(), workspace.appIds.end(), appId),
            workspace.appIds.end());
    }
    const auto found = std::find_if(
        workspaces_.begin(), workspaces_.end(),
        [workspaceId](const Workspace& item) { return item.id == workspaceId; });
    found->appIds.push_back(appId);
    return true;
}

bool WorkspaceManager::removeApp(const std::string& appId) {
    if (!validAppId(appId)) return false;
    bool removed = false;
    for (auto& workspace : workspaces_) {
        const auto oldSize = workspace.appIds.size();
        workspace.appIds.erase(
            std::remove(workspace.appIds.begin(), workspace.appIds.end(), appId),
            workspace.appIds.end());
        removed = removed || workspace.appIds.size() != oldSize;
    }
    return removed;
}

std::size_t WorkspaceManager::activeId() const { return activeId_; }

const Workspace* WorkspaceManager::active() const { return find(activeId_); }

const Workspace* WorkspaceManager::find(std::size_t id) const {
    const auto found = std::find_if(
        workspaces_.begin(), workspaces_.end(),
        [id](const Workspace& item) { return item.id == id; });
    return found == workspaces_.end() ? nullptr : &*found;
}

std::vector<Workspace> WorkspaceManager::workspaces() const {
    return workspaces_;
}

std::size_t WorkspaceManager::size() const { return workspaces_.size(); }

} // namespace Core
} // namespace ZOS
