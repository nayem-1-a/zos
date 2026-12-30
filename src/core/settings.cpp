#include "settings.hpp"

#include <algorithm>
#include <cctype>
#include <limits>

namespace ZOS {
namespace Core {

SettingsStore::SettingsStore(unsigned schemaVersion)
    : schemaVersion_(schemaVersion == 0 ? 1 : schemaVersion) {}

bool SettingsStore::validKey(const std::string& key) {
    if (key.empty() || key == "." || key == "..") {
        return false;
    }
    return std::all_of(key.begin(), key.end(), [](unsigned char ch) {
        return std::isalnum(ch) != 0 || ch == '.' || ch == '_' || ch == '-';
    });
}

bool SettingsStore::validValue(const SettingDefinition& definition,
                               const std::string& value) {
    switch (definition.type) {
    case SettingType::Boolean:
        return value == "true" || value == "false";
    case SettingType::Integer: {
        if (value.empty()) return false;
        std::size_t used = 0;
        long long number = 0;
        try {
            number = std::stoll(value, &used);
        } catch (...) {
            return false;
        }
        if (used != value.size()) return false;
        if (!definition.minimum.empty()) {
            try {
                if (number < std::stoll(definition.minimum)) return false;
            } catch (...) { return false; }
        }
        if (!definition.maximum.empty()) {
            try {
                if (number > std::stoll(definition.maximum)) return false;
            } catch (...) { return false; }
        }
        return true;
    }
    case SettingType::Text:
        return value.find('\0') == std::string::npos;
    }
    return false;
}

bool SettingsStore::define(const SettingDefinition& definition) {
    if (!validKey(definition.key) || definitions_.count(definition.key) != 0 ||
        !validValue(definition, definition.defaultValue)) {
        return false;
    }
    definitions_.emplace(definition.key, definition);
    values_.emplace(definition.key, definition.defaultValue);
    return true;
}

bool SettingsStore::set(const std::string& key, const std::string& value) {
    const auto definition = definitions_.find(key);
    if (definition == definitions_.end() ||
        !validValue(definition->second, value)) {
        return false;
    }
    values_[key] = value;
    return true;
}

bool SettingsStore::reset(const std::string& key) {
    const auto definition = definitions_.find(key);
    if (definition == definitions_.end()) return false;
    values_[key] = definition->second.defaultValue;
    return true;
}

bool SettingsStore::get(const std::string& key, std::string& value) const {
    const auto found = values_.find(key);
    if (found == values_.end()) return false;
    value = found->second;
    return true;
}

std::vector<SettingValue> SettingsStore::values() const {
    std::vector<SettingValue> result;
    result.reserve(values_.size());
    for (const auto& item : values_) {
        result.push_back({item.first, item.second});
    }
    return result;
}

unsigned SettingsStore::schemaVersion() const { return schemaVersion_; }
std::size_t SettingsStore::size() const { return definitions_.size(); }

const char* settingTypeName(SettingType type) {
    switch (type) {
    case SettingType::Boolean: return "boolean";
    case SettingType::Integer: return "integer";
    case SettingType::Text: return "text";
    }
    return "unknown";
}

} // namespace Core
} // namespace ZOS
