#include <iostream>
#include <string>
#include "settings.hpp"

namespace {
bool require(bool condition, const char* message) {
    if (!condition) std::cerr << "FAIL: " << message << "\n";
    return condition;
}
}

int main() {
    using namespace ZOS::Core;
    SettingsStore settings(2);
    bool passed = true;
    passed &= require(settings.schemaVersion() == 2, "schema version should be retained");
    passed &= require(settings.define({"appearance.dark-mode", SettingType::Boolean, "false", "", ""}),
                      "valid boolean setting should be defined");
    passed &= require(settings.define({"display.scale", SettingType::Integer, "100", "50", "200"}),
                      "bounded integer setting should be defined");
    passed &= require(settings.define({"profile.name", SettingType::Text, "ZOS", "", ""}),
                      "text setting should be defined");
    passed &= require(!settings.define({"../unsafe", SettingType::Text, "x", "", ""}),
                      "invalid keys should be rejected");
    passed &= require(!settings.define({"display.scale", SettingType::Integer, "100", "0", "300"}),
                      "duplicate keys should be rejected");
    passed &= require(settings.size() == 3, "only valid unique settings should exist");

    std::string value;
    passed &= require(settings.get("appearance.dark-mode", value) && value == "false",
                      "default values should be readable");
    passed &= require(settings.set("appearance.dark-mode", "true"),
                      "valid boolean value should be accepted");
    passed &= require(!settings.set("appearance.dark-mode", "yes"),
                      "invalid boolean value should be rejected");
    passed &= require(settings.set("display.scale", "150"),
                      "integer inside range should be accepted");
    passed &= require(!settings.set("display.scale", "201"),
                      "integer above range should be rejected");
    passed &= require(!settings.set("display.scale", "not-a-number"),
                      "non-integer value should be rejected");
    passed &= require(settings.set("profile.name", "My ZOS"),
                      "text value should be accepted");
    passed &= require(settings.reset("appearance.dark-mode"),
                      "setting should reset to default");
    passed &= require(settings.get("appearance.dark-mode", value) && value == "false",
                      "reset should restore the default");
    passed &= require(!settings.get("missing", value), "unknown setting should not be readable");
    passed &= require(!settings.reset("missing"), "unknown setting should not reset");
    passed &= require(settings.values().size() == 3, "settings snapshot should list definitions");
    if (passed) std::cout << "ZOS settings tests passed.\n";
    return passed ? 0 : 1;
}
