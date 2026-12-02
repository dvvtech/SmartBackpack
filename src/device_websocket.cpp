#include "device_websocket.h"

#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsClient.h>

#include "rfid_mappings.h"
#include "rfid_scanner.h"
#include "device_settings.h"
#include "wifi_provisioning.h"

namespace {
constexpr char API_HOST[] = "api.scanbox.tech";
constexpr uint16_t API_PORT = 443;
constexpr unsigned long RECONNECT_INTERVAL_MS = 5000;

const char ISRG_ROOT_X1_CA[] PROGMEM =
    "-----BEGIN CERTIFICATE-----\n"
    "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\n"
    "-----END CERTIFICATE-----\n";

WebSocketsClient webSocket;
bool webSocketStarted = false;
uint16_t activeTagScanSubjectId = 0;
bool activeScheduleScan = false;
uint16_t candidateTagSubjectId = 0;
String candidateRfidTag;

void appendJsonEscaped(String& target, const String& value) {
  for (size_t i = 0; i < value.length(); ++i) {
    const char c = value[i];
    switch (c) {
      case '"': target += "\\\""; break;
      case '\\': target += "\\\\"; break;
      case '\n': target += "\\n"; break;
      case '\r': target += "\\r"; break;
      case '\t': target += "\\t"; break;
      default:
        if (static_cast<uint8_t>(c) < 0x20) {
          char escaped[7];
          snprintf(escaped, sizeof(escaped), "\\u%04x",
                   static_cast<unsigned int>(static_cast<uint8_t>(c)));
          target += escaped;
        } else {
          target += c;
        }
    }
  }
}

bool readJsonHex4(const String& message, int index, uint32_t& value) {
  if (index + 4 > static_cast<int>(message.length())) return false;

  uint32_t parsed = 0;
  for (int i = 0; i < 4; ++i) {
    const char c = message[index + i];
    parsed <<= 4;
    if (c >= '0' && c <= '9') parsed |= static_cast<uint32_t>(c - '0');
    else if (c >= 'a' && c <= 'f') parsed |= static_cast<uint32_t>(c - 'a' + 10);
    else if (c >= 'A' && c <= 'F') parsed |= static_cast<uint32_t>(c - 'A' + 10);
    else return false;
  }
  value = parsed;
  return true;
}

void appendUtf8(String& target, uint32_t codePoint) {
  if (codePoint < 0x80) {
    target += static_cast<char>(codePoint);
  } else if (codePoint < 0x800) {
    target += static_cast<char>(0xC0 | (codePoint >> 6));
    target += static_cast<char>(0x80 | (codePoint & 0x3F));
  } else if (codePoint < 0x10000) {
    target += static_cast<char>(0xE0 | (codePoint >> 12));
    target += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
    target += static_cast<char>(0x80 | (codePoint & 0x3F));
  } else {
    target += static_cast<char>(0xF0 | (codePoint >> 18));
    target += static_cast<char>(0x80 | ((codePoint >> 12) & 0x3F));
    target += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
    target += static_cast<char>(0x80 | (codePoint & 0x3F));
  }
}

String buildTagMappingsMessage() {
  const std::vector<RfidTagMapping> mappings = rfidMappingsList();
  String message = "{\"type\":\"tagMappings\",\"mappings\":[";
  for (size_t i = 0; i < mappings.size(); ++i) {
    if (i != 0) message += ",";
    message += "{\"subjectId\":" + String(mappings[i].subjectId) +
        ",\"rfidTag\":\"" + mappings[i].rfidTag + "\"}";
  }
  message += "]}";
  return message;
}

void sendTagMappings() {
  String message = buildTagMappingsMessage();
  webSocket.sendTXT(message);
}

void sendDeviceClass(bool updated = false) {
  const String className = deviceSettingsClass();
  String message = "{\"type\":\"deviceClass\",\"className\":\"" + className +
      "\",\"updated\":" + String(updated ? "true" : "false") + "}";
  webSocket.sendTXT(message);
}

void sendDeviceName(bool updated = false) {
  String message = "{\"type\":\"deviceName\",\"name\":\"";
  appendJsonEscaped(message, deviceSettingsName());
  message += "\",\"updated\":";
  message += updated ? "true" : "false";
  message += "}";
  webSocket.sendTXT(message);
}

void sendScanDuration(bool updated = false) {
  String message = "{\"type\":\"scanDuration\",\"seconds\":" +
      String(static_cast<unsigned int>(deviceSettingsScanDurationSeconds())) +
      ",\"updated\":" + String(updated ? "true" : "false") + "}";
  webSocket.sendTXT(message);
}

bool readSubjectId(const String& message, uint16_t& subjectId) {
  const int keyIndex = message.indexOf("\"subjectId\"");
  if (keyIndex < 0) return false;
  const int colonIndex = message.indexOf(':', keyIndex);
  if (colonIndex < 0) return false;

  int valueIndex = colonIndex + 1;
  while (valueIndex < static_cast<int>(message.length()) && message[valueIndex] == ' ') ++valueIndex;
  if (valueIndex >= static_cast<int>(message.length()) || !isDigit(message[valueIndex])) return false;

  unsigned long parsed = 0;
  while (valueIndex < static_cast<int>(message.length()) && isDigit(message[valueIndex])) {
    parsed = parsed * 10 + static_cast<unsigned long>(message[valueIndex] - '0');
    if (parsed > 65535) return false;
    ++valueIndex;
  }
  if (parsed == 0) return false;
  subjectId = static_cast<uint16_t>(parsed);
  return true;
}

bool readJsonUInt(const String& message, const char* key, uint32_t& value) {
  const String keyToken = String("\"") + key + "\"";
  const int keyIndex = message.indexOf(keyToken);
  if (keyIndex < 0) return false;
  const int colonIndex = message.indexOf(':', keyIndex + keyToken.length());
  if (colonIndex < 0) return false;

  int valueIndex = colonIndex + 1;
  while (valueIndex < static_cast<int>(message.length()) && message[valueIndex] == ' ') ++valueIndex;
  if (valueIndex >= static_cast<int>(message.length()) || !isDigit(message[valueIndex])) return false;

  unsigned long parsed = 0;
  while (valueIndex < static_cast<int>(message.length()) && isDigit(message[valueIndex])) {
    parsed = parsed * 10 + static_cast<unsigned long>(message[valueIndex] - '0');
    if (parsed > 100000UL) return false;
    ++valueIndex;
  }
  value = static_cast<uint32_t>(parsed);
  return true;
}

bool readJsonString(const String& message, const char* key, String& value) {
  const String keyToken = String("\"") + key + "\"";
  const int keyIndex = message.indexOf(keyToken);
  if (keyIndex < 0) return false;
  const int colonIndex = message.indexOf(':', keyIndex + keyToken.length());
  if (colonIndex < 0) return false;

  int valueIndex = colonIndex + 1;
  while (valueIndex < static_cast<int>(message.length()) && message[valueIndex] == ' ') ++valueIndex;
  if (valueIndex >= static_cast<int>(message.length()) || message[valueIndex] != '\"') return false;
  ++valueIndex;

  String parsed;
  while (valueIndex < static_cast<int>(message.length())) {
    const char c = message[valueIndex];
    if (c == '\"') {
      value = parsed;
      return true;
    }
    if (c != '\\') {
      parsed += c;
      ++valueIndex;
      continue;
    }

    ++valueIndex;
    if (valueIndex >= static_cast<int>(message.length())) return false;
    const char escaped = message[valueIndex];
    switch (escaped) {
      case '\"': parsed += '\"'; break;
      case '\\': parsed += '\\'; break;
      case '/': parsed += '/'; break;
      case 'b': parsed += '\b'; break;
      case 'f': parsed += '\f'; break;
      case 'n': parsed += '\n'; break;
      case 'r': parsed += '\r'; break;
      case 't': parsed += '\t'; break;
      case 'u': {
        uint32_t codePoint = 0;
        if (!readJsonHex4(message, valueIndex + 1, codePoint)) return false;
        appendUtf8(parsed, codePoint);
        valueIndex += 4;
        break;
      }
      default:
        return false;
    }
    ++valueIndex;
  }
  return false;
}

void sendTagScanResult(const RfidTimedScanResult& result) {
  const uint16_t subjectId = activeTagScanSubjectId;
  activeTagScanSubjectId = 0;

  String response = "{\"type\":\"tagScanResult\",\"subjectId\":" + String(subjectId);
  if (result.tags.size() == 1) {
    candidateTagSubjectId = subjectId;
    candidateRfidTag = result.tags[0];
    response += ",\"success\":true,\"rfidTag\":\"" + candidateRfidTag + "\"}";
  } else {
    candidateTagSubjectId = 0;
    candidateRfidTag = "";
    response += ",\"success\":false,\"tagCount\":" + String(result.tags.size()) + "}";
  }
  webSocket.sendTXT(response);
  Serial.printf("[WS] Timed RFID scan finished for subject %u; tags=%u\n",
                subjectId, static_cast<unsigned>(result.tags.size()));
}

void sendScheduleScanResult(const RfidTimedScanResult& result) {
  activeScheduleScan = false;
  String response = "{\"type\":\"scheduleScanResult\",\"success\":true,\"tags\":[";
  for (size_t i = 0; i < result.tags.size(); ++i) {
    if (i != 0) response += ",";
    response += "\"" + result.tags[i] + "\"";
  }
  response += "]}";
  webSocket.sendTXT(response);
  Serial.printf("[WS] Schedule scan finished; unique tags=%u\n",
                static_cast<unsigned>(result.tags.size()));
}

void sendNewTags() {
  const std::vector<String> tags = rfidScannerTakeNewTags();
  for (const String& tag : tags) {
    if (activeScheduleScan) {
      // Отправляем каждую новую метку сразу, не дожидаясь конца скана.
      webSocket.sendTXT("{\"type\":\"scheduleScanTag\",\"rfidTag\":\"" + tag + "\"}");
      Serial.printf("[WS] Live schedule tag: %s\n", tag.c_str());
    } else if (activeTagScanSubjectId != 0) {
      webSocket.sendTXT("{\"type\":\"tagScanTag\",\"subjectId\":" + String(activeTagScanSubjectId) +
                        ",\"rfidTag\":\"" + tag + "\"}");
      Serial.printf("[WS] Live tag for subject %u: %s\n", activeTagScanSubjectId, tag.c_str());
    }
  }
}

void onWebSocketEvent(WStype_t eventType, uint8_t* payload, size_t length) {
  switch (eventType) {
    case WStype_CONNECTED:
      Serial.printf("[WS] Connected to %s:%u\n", API_HOST, API_PORT);
      webSocket.sendTXT("{\"type\":\"deviceConnected\"}");
      sendTagMappings();
      sendDeviceClass();
      sendDeviceName();
      sendScanDuration();
      Serial.println("[WS] RFID subject mappings and device settings sent to API.");
      break;

    case WStype_DISCONNECTED:
      Serial.println("[WS] Disconnected from ScanBox API.");
      break;

    case WStype_TEXT: {
      String message;
      message.reserve(length);
      for (size_t i = 0; i < length; ++i) {
        message += static_cast<char>(payload[i]);
      }

      if (message.indexOf("\"type\":\"scan\"") >= 0) {
        Serial.printf("[WS] Scan request received: %s\n", message.c_str());
        webSocket.sendTXT("{\"type\":\"scanReceived\"}");
      } else if (message.indexOf("\"type\":\"scanSchedule\"") >= 0) {
        const uint8_t scanDurationSeconds = deviceSettingsScanDurationSeconds();
        const uint32_t scanDurationMs = static_cast<uint32_t>(scanDurationSeconds) * 1000UL;
        if (!rfidScannerStartTimedScan(scanDurationMs)) {
          webSocket.sendTXT("{\"type\":\"scheduleScanResult\",\"success\":false,\"message\":\"Сканирование уже выполняется.\"}");
          break;
        }
        activeScheduleScan = true;
        activeTagScanSubjectId = 0;
        Serial.printf("[WS] Starting a %u-second RFID scan for the schedule.\n",
                      static_cast<unsigned>(scanDurationSeconds));
      } else if (message.indexOf("\"type\":\"resetWifi\"") >= 0) {
        if (!wifiProvisioningClearSavedCredentials()) {
          webSocket.sendTXT("{\"type\":\"wifiResetFailed\",\"message\":\"Не удалось удалить сохранённые данные Wi-Fi.\"}");
          break;
        }
        webSocket.sendTXT("{\"type\":\"wifiResetStarted\"}");
        wifiProvisioningRequestSetup();
        Serial.println("[WS] Wi-Fi reset requested by the user.");
      } else if (message.indexOf("\"type\":\"setClass\"") >= 0) {
        String className;
        const bool parsed = readJsonString(message, "className", className);
        if (!parsed || !deviceSettingsIsValidClass(className)) {
          webSocket.sendTXT("{\"type\":\"deviceClassUpdateFailed\",\"message\":\"Выберите класс 8А, 8Б или 8В.\"}");
          break;
        }
        if (!deviceSettingsSetClass(className)) {
          webSocket.sendTXT("{\"type\":\"deviceClassUpdateFailed\",\"message\":\"Не удалось сохранить класс в памяти устройства.\"}");
          break;
        }
        sendDeviceClass(true);
        Serial.printf("[WS] School class saved on device: %s\n", className.length() ? className.c_str() : "not set");
      } else if (message.indexOf("\"type\":\"setDeviceName\"") >= 0) {
        String name;
        const bool parsed = readJsonString(message, "name", name);
        name.trim();
        if (!parsed || !deviceSettingsIsValidName(name)) {
          webSocket.sendTXT("{\"type\":\"deviceNameUpdateFailed\",\"message\":\"Проверьте имя устройства: до 40 символов, без переносов строк.\"}");
          break;
        }
        if (!deviceSettingsSetName(name)) {
          webSocket.sendTXT("{\"type\":\"deviceNameUpdateFailed\",\"message\":\"Не удалось сохранить имя в памяти устройства.\"}");
          break;
        }
        sendDeviceName(true);
        Serial.printf("[WS] Device name saved: %s\n", name.length() ? name.c_str() : "not set");
      } else if (message.indexOf("\"type\":\"setScanDuration\"") >= 0) {
        uint32_t seconds = 0;
        if (!readJsonUInt(message, "seconds", seconds)
            || seconds > 255
            || !deviceSettingsIsValidScanDuration(static_cast<uint8_t>(seconds))) {
          webSocket.sendTXT("{\"type\":\"scanDurationUpdateFailed\",\"message\":\"Выберите длительность сканирования от 3 до 20 секунд.\"}");
          break;
        }
        if (!deviceSettingsSetScanDurationSeconds(static_cast<uint8_t>(seconds))) {
          webSocket.sendTXT("{\"type\":\"scanDurationUpdateFailed\",\"message\":\"Не удалось сохранить длительность сканирования в памяти устройства.\"}");
          break;
        }
        sendScanDuration(true);
        Serial.printf("[WS] Scan duration saved on device: %lu s\n",
                      static_cast<unsigned long>(seconds));
      } else if (message.indexOf("\"type\":\"deleteTagMapping\"") >= 0) {
        uint16_t subjectId = 0;
        if (!readSubjectId(message, subjectId)) {
          webSocket.sendTXT("{\"type\":\"tagMappingDeleted\",\"success\":false,\"message\":\"Invalid subjectId\"}");
          break;
        }

        const bool removed = rfidMappingRemove(subjectId);
        String response = "{\"type\":\"tagMappingDeleted\",\"subjectId\":" + String(subjectId) +
            ",\"success\":" + String(removed ? "true" : "false") + "}";
        webSocket.sendTXT(response);
        sendTagMappings();
        Serial.printf("[WS] RFID mapping delete for subject %u: %s\n", subjectId, removed ? "removed" : "not found");
      } else if (message.indexOf("\"type\":\"scanTag\"") >= 0) {
        uint16_t subjectId = 0;
        if (!readSubjectId(message, subjectId)) {
          webSocket.sendTXT("{\"type\":\"tagScanResult\",\"success\":false,\"tagCount\":0,\"message\":\"Предмет не выбран.\"}");
          break;
        }
        if (!rfidScannerStartTimedScan(2000)) {
          String response = "{\"type\":\"tagScanResult\",\"subjectId\":" + String(subjectId) +
              ",\"success\":false,\"tagCount\":0,\"message\":\"Сканирование уже выполняется.\"}";
          webSocket.sendTXT(response);
          break;
        }
        candidateTagSubjectId = 0;
        candidateRfidTag = "";
        activeScheduleScan = false;
        activeTagScanSubjectId = subjectId;
        Serial.printf("[WS] Starting a 2-second RFID scan for subject %u.\n", subjectId);
      } else if (message.indexOf("\"type\":\"confirmTagMapping\"") >= 0) {
        uint16_t subjectId = 0;
        String rfidTag;
        const bool parsed = readSubjectId(message, subjectId) && readJsonString(message, "rfidTag", rfidTag);
        const bool isCandidate = parsed && subjectId == candidateTagSubjectId && rfidTag == candidateRfidTag;
        const uint16_t existingSubjectId = isCandidate ? rfidMappingSubjectIdForTag(rfidTag) : 0;
        const bool alreadyBound = existingSubjectId != 0 && existingSubjectId != subjectId;
        const bool saved = isCandidate && !alreadyBound && rfidMappingSave(subjectId, rfidTag);
        if (saved) {
          candidateTagSubjectId = 0;
          candidateRfidTag = "";
        } else if (alreadyBound) {
          candidateTagSubjectId = 0;
          candidateRfidTag = "";
        }
        String response = "{\"type\":\"tagMappingSaved\",\"subjectId\":" + String(subjectId) +
            ",\"success\":" + String(saved ? "true" : "false");
        if (alreadyBound) {
          response += ",\"reason\":\"tagAlreadyBound\",\"existingSubjectId\":" + String(existingSubjectId);
        }
        response += "}";
        webSocket.sendTXT(response);
        if (saved) sendTagMappings();
        Serial.printf("[WS] RFID mapping save for subject %u: %s\n", subjectId, saved ? "saved" : "rejected");
      } else {
        Serial.printf("[WS] Message received: %s\n", message.c_str());
      }
      break;
    }

    case WStype_ERROR:
      Serial.println("[WS] Connection error.");
      break;

    default:
      break;
  }
}
}  // namespace

void deviceWebSocketLoop() {
  if (WiFi.status() != WL_CONNECTED) {
    if (webSocketStarted) {
      webSocket.disconnect();
      webSocketStarted = false;
    }
    return;
  }

  if (!webSocketStarted) {
    String macAddress = WiFi.macAddress();
    macAddress.replace(":", "%3A");
    const String pairingToken = wifiProvisioningPairingToken();
    if (pairingToken.length() == 0) {
      Serial.println("[WS] Could not load the device pairing code.");
      return;
    }
    const String path = "/ws?role=device&mac=" + macAddress + "&token=" + pairingToken;
    Serial.printf("[WS] Connecting to wss://%s:%u%s\n", API_HOST, API_PORT, path.c_str());

    webSocket.beginSslWithCA(API_HOST, API_PORT, path.c_str(), ISRG_ROOT_X1_CA);
    webSocket.onEvent(onWebSocketEvent);
    webSocket.setReconnectInterval(RECONNECT_INTERVAL_MS);
    webSocketStarted = true;
  }

  webSocket.loop();
  sendNewTags();
  if (activeScheduleScan) {
    const RfidTimedScanResult result = rfidScannerTakeTimedScanResult();
    if (result.ready) sendScheduleScanResult(result);
  } else if (activeTagScanSubjectId != 0) {
    const RfidTimedScanResult result = rfidScannerTakeTimedScanResult();
    if (result.ready) sendTagScanResult(result);
  }
}
