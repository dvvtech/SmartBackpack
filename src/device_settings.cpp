#include "device_settings.h"

#include <Preferences.h>

namespace {
constexpr char DEVICE_SETTINGS_NAMESPACE[] = "device-settings";
constexpr char DEVICE_CLASS_KEY[] = "school-class";
constexpr char DEVICE_NAME_KEY[] = "device-name";
constexpr char SCAN_DURATION_KEY[] = "scan-duration";
constexpr size_t DEVICE_NAME_MAX_LENGTH = 120;  // bytes; fits 40 Cyrillic characters
constexpr uint8_t DEFAULT_SCAN_DURATION_SECONDS = 5;
constexpr uint8_t MIN_SCAN_DURATION_SECONDS = 3;
constexpr uint8_t MAX_SCAN_DURATION_SECONDS = 20;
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

bool deviceSettingsIsValidScanDuration(uint8_t seconds) {
  return seconds >= MIN_SCAN_DURATION_SECONDS && seconds <= MAX_SCAN_DURATION_SECONDS;
}

uint8_t deviceSettingsScanDurationSeconds() {
  Preferences preferences;
  if (!preferences.begin(DEVICE_SETTINGS_NAMESPACE, true)) {
    return DEFAULT_SCAN_DURATION_SECONDS;
  }
  const int seconds = preferences.getInt(SCAN_DURATION_KEY, DEFAULT_SCAN_DURATION_SECONDS);
  preferences.end();
  if (seconds < MIN_SCAN_DURATION_SECONDS || seconds > MAX_SCAN_DURATION_SECONDS) {
    return DEFAULT_SCAN_DURATION_SECONDS;
  }
  return static_cast<uint8_t>(seconds);
}

bool deviceSettingsSetScanDurationSeconds(uint8_t seconds) {
  if (!deviceSettingsIsValidScanDuration(seconds)) return false;

  Preferences preferences;
  if (!preferences.begin(DEVICE_SETTINGS_NAMESPACE, false)) return false;
  const bool saved = preferences.putInt(SCAN_DURATION_KEY, seconds) != 0;
  preferences.end();
  return saved;
}
