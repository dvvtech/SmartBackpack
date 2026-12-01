#include "device_settings.h"

#include <Preferences.h>

namespace {
constexpr char DEVICE_SETTINGS_NAMESPACE[] = "device-settings";
constexpr char DEVICE_CLASS_KEY[] = "school-class";
constexpr char DEVICE_NAME_KEY[] = "device-name";
constexpr size_t DEVICE_NAME_MAX_LENGTH = 120;  // bytes; fits 40 Cyrillic characters
}

bool deviceSettingsIsValidClass(const String& className) {
  return className.length() == 0
      || className == "8А"
      || className == "8Б"
      || className == "8В";
}

String deviceSettingsClass() {
  Preferences preferences;
  if (!preferences.begin(DEVICE_SETTINGS_NAMESPACE, true)) return "";
  const String className = preferences.getString(DEVICE_CLASS_KEY, "");
  preferences.end();
  return deviceSettingsIsValidClass(className) ? className : "";
}

bool deviceSettingsSetClass(const String& className) {
  if (!deviceSettingsIsValidClass(className)) return false;

  Preferences preferences;
  if (!preferences.begin(DEVICE_SETTINGS_NAMESPACE, false)) return false;
  const bool saved = className.length() == 0
      ? (preferences.remove(DEVICE_CLASS_KEY) || !preferences.isKey(DEVICE_CLASS_KEY))
      : preferences.putString(DEVICE_CLASS_KEY, className) != 0;
  preferences.end();
  return saved;
}

bool deviceSettingsIsValidName(const String& name) {
  if (name.length() > DEVICE_NAME_MAX_LENGTH) return false;
  for (size_t i = 0; i < name.length(); ++i) {
    if (static_cast<uint8_t>(name[i]) < 0x20) return false;
  }
  return true;
}

String deviceSettingsName() {
  Preferences preferences;
  if (!preferences.begin(DEVICE_SETTINGS_NAMESPACE, true)) return "";
  const String name = preferences.getString(DEVICE_NAME_KEY, "");
  preferences.end();
  return deviceSettingsIsValidName(name) ? name : "";
}

bool deviceSettingsSetName(const String& name) {
  if (!deviceSettingsIsValidName(name)) return false;

  Preferences preferences;
  if (!preferences.begin(DEVICE_SETTINGS_NAMESPACE, false)) return false;
  const bool saved = name.length() == 0
      ? (preferences.remove(DEVICE_NAME_KEY) || !preferences.isKey(DEVICE_NAME_KEY))
      : preferences.putString(DEVICE_NAME_KEY, name) != 0;
  preferences.end();
  return saved;
}
