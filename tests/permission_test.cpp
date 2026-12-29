#include <iostream>
#include <string>

#include "permission.hpp"

namespace {

bool require(bool condition, const char* message) {
    if (!condition) {
        std::cerr << "FAIL: " << message << "\n";
    }
    return condition;
}

} // namespace

int main() {
    ZOS::Core::PermissionBroker broker;
    using ZOS::Core::Permission;

    bool passed = true;
    passed &= require(!broker.isGranted("org.zos.notes", Permission::Camera),
                      "permissions must be denied by default");
    passed &= require(broker.grant("org.zos.notes", Permission::Camera),
                      "valid app can request an explicit grant");
    passed &= require(broker.isGranted("org.zos.notes", Permission::Camera),
                      "explicit grant should be visible");
    passed &= require(!broker.isGranted("org.zos.files", Permission::Camera),
                      "a grant must not leak to another app");
    passed &= require(!broker.grant("org.zos.notes", Permission::Camera),
                      "duplicate grants must be rejected");
    passed &= require(broker.grant("org.zos.notes", Permission::Files),
                      "one app can hold multiple distinct grants");
    passed &= require(broker.grantCount("org.zos.notes") == 2,
                      "grant count should be scoped to the app");
    passed &= require(broker.revoke("org.zos.notes", Permission::Camera),
                      "an existing grant should be revocable");
    passed &= require(!broker.isGranted("org.zos.notes", Permission::Camera),
                      "revoked permission should be denied");
    passed &= require(!broker.revoke("org.zos.notes", Permission::Camera),
                      "revoking a missing grant should report no change");
    passed &= require(!broker.grant("../untrusted", Permission::Files),
                      "invalid app identifiers must be rejected");
    passed &= require(!broker.isGranted("../untrusted", Permission::Files),
                      "invalid app identifiers must never receive grants");
    passed &= require(std::string(ZOS::Core::permissionName(
                          Permission::BackgroundActivity)) ==
                          "background-activity",
                      "permission names should be stable");

    if (passed) {
        std::cout << "ZOS permission tests passed.\n";
    }
    return passed ? 0 : 1;
}
