#include <iostream>
#include <string>
#include "workspace.hpp"

namespace {
bool require(bool condition, const char* message) {
    if (!condition) std::cerr << "FAIL: " << message << "\n";
    return condition;
}
}

int main() {
    using namespace ZOS::Core;
    WorkspaceManager manager;
    bool passed = true;

    passed &= require(manager.size() == 1 && manager.activeId() == 1,
                      "manager should start with one active workspace");
    passed &= require(manager.active() != nullptr &&
                          manager.active()->name == "Workspace 1",
                      "default workspace should be named");
    passed &= require(!manager.remove(1),
                      "the only active workspace cannot be removed");
    const auto work = manager.create("Work");
    const auto study = manager.create("Study");
    passed &= require(work != 0 && study != 0 && work != study,
                      "valid workspaces should receive unique IDs");
    passed &= require(manager.create("Work") == 0,
                      "duplicate workspace names should be rejected");
    passed &= require(manager.create("") == 0,
                      "empty workspace names should be rejected");
    passed &= require(manager.activate(work) && manager.activeId() == work,
                      "existing workspace should become active");
    passed &= require(!manager.remove(work),
                      "active workspace cannot be removed");
    passed &= require(manager.moveApp("org.zos.editor", work),
                      "app should move to a valid workspace");
    passed &= require(manager.find(work)->appIds.size() == 1,
                      "workspace should contain moved app");
    passed &= require(manager.moveApp("org.zos.editor", study),
                      "app should move between workspaces");
    passed &= require(manager.find(work)->appIds.empty() &&
                          manager.find(study)->appIds.size() == 1,
                      "app must not be duplicated across workspaces");
    passed &= require(!manager.moveApp("../bad", work),
                      "invalid app identifiers should be rejected");
    passed &= require(manager.rename(study, "Research"),
                      "workspace should be renameable");
    passed &= require(!manager.rename(study, "Work"),
                      "duplicate workspace names should be rejected");
    passed &= require(manager.activate(1), "default workspace can be activated");
    passed &= require(manager.removeApp("org.zos.editor"),
                      "app can be removed from all workspaces");
    passed &= require(manager.find(study)->appIds.empty(),
                      "removed app should no longer be assigned");
    passed &= require(manager.remove(study), "inactive workspace can be removed");
    passed &= require(!manager.find(study), "removed workspace should disappear");
    if (passed) std::cout << "ZOS workspace tests passed.\n";
    return passed ? 0 : 1;
}
