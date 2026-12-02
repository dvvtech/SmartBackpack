#pragma once

#include <Arduino.h>

String deviceSettingsClass();
bool deviceSettingsSetClass(const String& className);
bool deviceSettingsIsValidClass(const String& className);

String deviceSettingsName();
bool deviceSettingsSetName(const String& name);
bool deviceSettingsIsValidName(const String& name);

uint8_t deviceSettingsScanDurationSeconds();
bool deviceSettingsSetScanDurationSeconds(uint8_t seconds);
bool deviceSettingsIsValidScanDuration(uint8_t seconds);
