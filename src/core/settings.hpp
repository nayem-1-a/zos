#pragma once

#include <map>
#include <string>
#include <vector>

namespace ZOS {
namespace Core {

enum class SettingType { Boolean, Integer, Text };

struct SettingDefinition {
    std::string key;
    SettingType type;
    std::string defaultValue;
    std::string minimum;
    std::string maximum;
};

struct SettingValue {
    std::string key;
    std::string value;
};

class SettingsStore {
public:
    explicit SettingsStore(unsigned schemaVersion = 1);

    bool define(const SettingDefinition& definition);
    bool set(const std::string& key, const std::string& value);
    bool reset(const std::string& key);
    bool get(const std::string& key, std::string& value) const;
    std::vector<SettingValue> values() const;
    unsigned schemaVersion() const;
    std::size_t size() const;

private:
    static bool validKey(const std::string& key);
    static bool validValue(const SettingDefinition& definition,
                           const std::string& value);
    std::map<std::string, SettingDefinition> definitions_;
    std::map<std::string, std::string> values_;
    unsigned schemaVersion_;
};

const char* settingTypeName(SettingType type);

} // namespace Core
} // namespace ZOS
