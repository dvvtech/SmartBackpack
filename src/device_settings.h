#pragma once

#include <Arduino.h>

String deviceSettingsClass();
bool deviceSettingsSetClass(const String& className);
bool deviceSettingsIsValidClass(const String& className);

String deviceSettingsName();
bool deviceSettingsSetName(const String& name);
bool deviceSettingsIsValidName(const String& name);
