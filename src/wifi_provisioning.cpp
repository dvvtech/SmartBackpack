#include "wifi_provisioning.h"

#include <Arduino.h>
#include <Preferences.h>
#include <WebServer.h>
#include <WiFi.h>
#include <esp_system.h>
#include "provisioning_page.h"
#include "scanbox_logos.h"

namespace {
constexpr char WIFI_CONFIG_NAMESPACE[] = "wifi-config";
constexpr char WIFI_SSID_KEY[] = "ssid";
constexpr char WIFI_PASSWORD_KEY[] = "password";
constexpr char WIFI_PAIRING_TOKEN_KEY[] = "pairing-token";
constexpr char SETUP_AP_SSID[] = "ScanBox-Setup";
constexpr unsigned long WIFI_CONNECT_TIMEOUT_MS = 20000;
constexpr int BOOT_BUTTON_PIN = 0;
constexpr unsigned long PAIRING_RECOVERY_HOLD_MS = 3000;
constexpr unsigned long PAIRING_RECOVERY_TIMEOUT_MS = 10UL * 60UL * 1000UL;
constexpr int MAX_SCAN_RESULTS = 40;

WebServer provisioningServer(80);
bool provisioningMode = false;
bool provisioningServerStarted = false;
bool pairingRecoveryMode = false;
unsigned long pairingRecoveryStartedAt = 0;
bool setupStartRequested = false;

const char* httpMethodName(HTTPMethod method) {
  switch (method) {
    case HTTP_GET: return "GET";
    case HTTP_POST: return "POST";
    case HTTP_PUT: return "PUT";
    case HTTP_DELETE: return "DELETE";
    case HTTP_OPTIONS: return "OPTIONS";
    case HTTP_HEAD: return "HEAD";
    default: return "OTHER";
  }
}

void sendLogo(const uint8_t* logo, size_t logoSize) {
  provisioningServer.sendHeader("Cache-Control", "public, max-age=86400");
  provisioningServer.send_P(200, "image/png", reinterpret_cast<PGM_P>(logo), logoSize);
}

void registerLogoServing() {
  provisioningServer.on("/scanbox-logo.png", HTTP_GET, []() {
    sendLogo(SCANBOX_LOGO_LIGHT, sizeof(SCANBOX_LOGO_LIGHT));
  });
  provisioningServer.on("/scanbox-logo-dark.png", HTTP_GET, []() {
    sendLogo(SCANBOX_LOGO_DARK, sizeof(SCANBOX_LOGO_DARK));
  });
}

String beginThemedPage(const String& title, const char* titleKey, const char* extraHead = nullptr) {
  String page;
  page.reserve(32768);
  page += "<!doctype html><html lang=\"ru\"><head><meta charset=\"utf-8\"><meta name=\"viewport\" content=\"width=device-width,initial-scale=1\"><title";
  if (titleKey != nullptr) {
    page += " data-i18n=\"";
    page += titleKey;
    page += "\"";
  }
  page += ">";
  page += title;
  page += "</title>";
  page += SCANBOX_UI_META_AND_INIT;
  page += SCANBOX_UI_STYLE;
  if (extraHead != nullptr) {
    page += extraHead;
  }
  page += "</head><body><div class=\"shell\"><header><a class=\"brand\" href=\"/\" aria-label=\"ScanBox\" title=\"На главную\" data-i18n-aria-label=\"brand.aria\" data-i18n-title=\"brand.title\"><img class=\"brand-logo brand-logo-light\" src=\"/scanbox-logo.png\" alt=\"\" width=\"174\" height=\"40\" aria-hidden=\"true\"><img class=\"brand-logo brand-logo-dark\" src=\"/scanbox-logo-dark.png\" alt=\"\" width=\"174\" height=\"40\" aria-hidden=\"true\"></a><div class=\"header-actions\">";
  page += SCANBOX_UI_HEADER_ACTIONS;
  page += "</div></header><main><section class=\"card\">";
  return page;
}

String endThemedPage() {
  String page;
  page += "</section></main></div>";
  page += SCANBOX_UI_SCRIPT;
  page += "</body></html>";
  return page;
}

void handleProvisioningRoot() {
  Serial.printf("[HTTP] %s %s -> provisioning page\n",
                httpMethodName(provisioningServer.method()), provisioningServer.uri().c_str());
  String page = beginThemedPage("Настройка SmartBackpack", "provisioning.title", PROVISIONING_PAGE_STYLE);
  page += PROVISIONING_PAGE_BODY;
  page += endThemedPage();
  provisioningServer.send(200, "text/html; charset=utf-8", page);
}

void handleNotFound() {
  Serial.printf("[HTTP] Unmatched request: %s %s\n",
                httpMethodName(provisioningServer.method()), provisioningServer.uri().c_str());
  handleProvisioningRoot();
}

void handlePairingRecoveryRoot() {
  Serial.printf("[HTTP] %s %s -> pairing recovery page\n",
                httpMethodName(provisioningServer.method()), provisioningServer.uri().c_str());

  String macAddress = WiFi.macAddress();
  macAddress.replace(":", "%3A");
  const String pairingToken = wifiProvisioningPairingToken();
  const String scanboxLink = "https://scanbox.tech/?mac=" + macAddress + "#token=" + pairingToken;

  String page = beginThemedPage("Восстановление ScanBox", "recovery.title");
  page += "<h1 data-i18n=\"recovery.heading\">Данные ScanBox</h1><p><span data-i18n=\"recovery.mac\">MAC-адрес:</span> <code>";
  page += WiFi.macAddress();
  page += "</code></p><p><span data-i18n=\"recovery.token\">Код сопряжения:</span> <strong>";
  page += pairingToken;
  page += "</strong></p><p data-i18n=\"recovery.instructions\">Переключите телефон с ScanBox-Setup на Wi-Fi сеть с доступом в интернет, затем откройте ссылку:</p><p><a class=\"button button-primary\" data-i18n=\"recovery.open\" href=\"";
  page += scanboxLink;
  page += "\">Открыть ScanBox и восстановить профиль</a></p><p class=\"hint\" data-i18n=\"recovery.hint\">Эта точка настройки автоматически отключится через 10 минут.</p>";
  page += endThemedPage();
  provisioningServer.send(200, "text/html; charset=utf-8", page);
}

bool connectToWiFi(const String& ssid, const String& password) {
  Serial.printf("[WiFi] Connecting to SSID: %s\n", ssid.c_str());
  WiFi.mode(provisioningMode ? WIFI_AP_STA : WIFI_STA);
  WiFi.begin(ssid.c_str(), password.c_str());

  const unsigned long startedAt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startedAt < WIFI_CONNECT_TIMEOUT_MS) {
    delay(250);
  }

  const bool connected = WiFi.status() == WL_CONNECTED;
  Serial.printf("[WiFi] %s; status=%d; IP=%s\n",
                connected ? "Connected" : "Connection failed",
                static_cast<int>(WiFi.status()), WiFi.localIP().toString().c_str());
  return connected;
}

struct ScannedNetwork {
  String ssid;
  int rssi = 0;
  uint8_t auth = 0;
};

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

void handleScanNetworks() {
  Serial.printf("[HTTP] %s %s -> Wi-Fi scan\n",
                httpMethodName(provisioningServer.method()), provisioningServer.uri().c_str());

  ScannedNetwork networks[MAX_SCAN_RESULTS];
  int networkCount = 0;

  const int found = WiFi.scanNetworks(false, false);
  Serial.printf("[WiFi] Scan finished; networks found: %d\n", found);

  if (found > 0) {
    for (int i = 0; i < found && networkCount < MAX_SCAN_RESULTS; ++i) {
      const String ssid = WiFi.SSID(i);
      if (ssid.length() == 0 || ssid == SETUP_AP_SSID) {
        continue;
      }

      bool duplicate = false;
      for (int j = 0; j < networkCount; ++j) {
        if (networks[j].ssid == ssid) {
          duplicate = true;
          break;
        }
      }
      if (duplicate) {
        continue;
      }

      networks[networkCount].ssid = ssid;
      networks[networkCount].rssi = WiFi.RSSI(i);
      networks[networkCount].auth = static_cast<uint8_t>(WiFi.encryptionType(i));
      ++networkCount;
    }
  }
  WiFi.scanDelete();

  // Show the strongest networks first.
  for (int i = 1; i < networkCount; ++i) {
    const ScannedNetwork current = networks[i];
    int j = i - 1;
    while (j >= 0 && networks[j].rssi < current.rssi) {
      networks[j + 1] = networks[j];
      --j;
    }
    networks[j + 1] = current;
  }

  if (found < 0) {
    provisioningServer.send(503, "application/json; charset=utf-8",
                            "{\"error\":\"scan-failed\"}");
    return;
  }

  String json;
  json.reserve(24 + networkCount * 48);
  json += "{\"networks\":[";
  for (int i = 0; i < networkCount; ++i) {
    if (i > 0) {
      json += ',';
    }
    json += "{\"ssid\":\"";
    appendJsonEscaped(json, networks[i].ssid);
    json += "\",\"rssi\":";
    json += networks[i].rssi;
    json += ",\"auth\":";
    json += static_cast<unsigned int>(networks[i].auth);
    json += '}';
  }
  json += "]}";

  provisioningServer.sendHeader("Cache-Control", "no-store");
  provisioningServer.send(200, "application/json; charset=utf-8", json);
}

void handleSaveWiFi() {
  Serial.printf("[HTTP] %s %s -> save Wi-Fi settings\n",
                httpMethodName(provisioningServer.method()), provisioningServer.uri().c_str());
  const String ssid = provisioningServer.arg("ssid");
  const String password = provisioningServer.arg("password");

  if (ssid.length() == 0 || ssid.length() > 32 || password.length() > 63) {
    provisioningServer.send(400, "text/plain; charset=utf-8",
                            "Проверьте имя сети и пароль. Максимум: 32 и 63 символа.");
    return;
  }

  Serial.printf("Wi-Fi SSID: %s\n", ssid.c_str());

  if (!connectToWiFi(ssid, password)) {
    WiFi.disconnect(false);
    String page = beginThemedPage("Ошибка подключения", "error.title");
    page += "<h1 data-i18n=\"error.heading\">Не удалось подключиться к Wi-Fi</h1><p data-i18n=\"error.text\">Проверьте имя сети и пароль и попробуйте снова.</p><p><a class=\"button button-primary\" data-i18n=\"error.back\" href=\"/\">Вернуться к настройке</a></p>";
    page += endThemedPage();
    provisioningServer.send(200, "text/html; charset=utf-8", page);
    return;
  }

  Preferences preferences;
  if (!preferences.begin(WIFI_CONFIG_NAMESPACE, false)) {
    provisioningServer.send(500, "text/plain; charset=utf-8",
                            "Не удалось открыть хранилище настроек.");
    return;
  }
  preferences.putString(WIFI_SSID_KEY, ssid);
  preferences.putString(WIFI_PASSWORD_KEY, password);
  preferences.end();

  const String pairingToken = wifiProvisioningPairingToken();

  String macAddress = WiFi.macAddress();
  macAddress.replace(":", "%3A");
  const String redirectUrl = "https://scanbox.tech/?mac=" + macAddress;
  const String setupLink = redirectUrl + "#token=" + pairingToken;
  Serial.printf("[HTTP] Showing ScanBox link: %s\n", redirectUrl.c_str());

  String successPage = beginThemedPage("Wi-Fi подключен", "success.title");
  successPage += "<h1 data-i18n=\"success.heading\">Wi-Fi подключен</h1><p data-i18n=\"success.text\">Устройство подключилось к сети. Теперь вручную переключите телефон с ScanBox-Setup на Wi-Fi сеть с доступом в интернет, затем вернитесь на эту страницу и нажмите ссылку:</p><p><span data-i18n=\"success.token\">Код сопряжения:</span> <strong>";
  successPage += pairingToken;
  successPage += "</strong></p><p><a class=\"button button-primary\" data-i18n=\"success.open\" href=\"";
  successPage += setupLink;
  successPage += "\">Открыть ScanBox</a></p>";
  successPage += endThemedPage();
  provisioningServer.send(200, "text/html; charset=utf-8", successPage);
  Serial.println("[WiFi] Setup AP remains active for the phone to switch networks.");
}

bool connectToSavedWiFi() {
  Preferences preferences;
  if (!preferences.begin(WIFI_CONFIG_NAMESPACE, true)) {
    return false;
  }

  if (!preferences.isKey(WIFI_SSID_KEY) || !preferences.isKey(WIFI_PASSWORD_KEY)) {
    preferences.end();
    return false;
  }

  const String ssid = preferences.getString(WIFI_SSID_KEY, "");
  const String password = preferences.getString(WIFI_PASSWORD_KEY, "");
  preferences.end();

  if (ssid.length() == 0) {
    return false;
  }

  Serial.print("Подключение к Wi-Fi: ");
  Serial.println(ssid);

  if (connectToWiFi(ssid, password)) {
    Serial.print("Wi-Fi подключен, IP: ");
    Serial.println(WiFi.localIP());
    return true;
  }

  Serial.println("Не удалось подключиться к сохраненной сети.");
  WiFi.disconnect(true);
  return false;
}

void startWiFiProvisioning() {
  // AP_STA keeps the setup access point up while the station interface scans for networks.
  WiFi.mode(WIFI_AP_STA);
  if (!WiFi.softAP(SETUP_AP_SSID)) {
    Serial.println("Не удалось запустить точку доступа настройки.");
    return;
  }

  provisioningMode = true;
  provisioningServer.on("/", HTTP_GET, handleProvisioningRoot);
  provisioningServer.on("/scan", HTTP_GET, handleScanNetworks);
  provisioningServer.on("/save", HTTP_POST, handleSaveWiFi);
  provisioningServer.on("/favicon.ico", HTTP_GET, []() { provisioningServer.send(204); });
  registerLogoServing();
  provisioningServer.onNotFound(handleNotFound);
  provisioningServer.begin();
  provisioningServerStarted = true;

  Serial.print("Режим настройки Wi-Fi. Подключитесь к сети ");
  Serial.println(SETUP_AP_SSID);
  Serial.print("Откройте в браузере: http://");
  Serial.println(WiFi.softAPIP());
}

void startPairingRecovery() {
  Serial.println("[WiFi] Starting temporary pairing recovery access point.");
  WiFi.mode(WIFI_AP_STA);
  if (!WiFi.softAP(SETUP_AP_SSID)) {
    Serial.println("[WiFi] Could not start pairing recovery access point.");
    WiFi.mode(WIFI_STA);
    return;
  }

  if (!provisioningServerStarted) {
    provisioningServer.on("/", HTTP_GET, handlePairingRecoveryRoot);
    provisioningServer.on("/favicon.ico", HTTP_GET, []() { provisioningServer.send(204); });
    registerLogoServing();
    provisioningServer.onNotFound(handlePairingRecoveryRoot);
    provisioningServer.begin();
    provisioningServerStarted = true;
  }

  pairingRecoveryMode = true;
  pairingRecoveryStartedAt = millis();
  Serial.print("[WiFi] Recovery AP: ");
  Serial.println(SETUP_AP_SSID);
  Serial.print("[WiFi] Open http://");
  Serial.println(WiFi.softAPIP());
}

void stopPairingRecovery() {
  provisioningServer.stop();
  provisioningServerStarted = false;
  WiFi.softAPdisconnect(false);
  WiFi.mode(WIFI_STA);
  pairingRecoveryMode = false;
  Serial.println("[WiFi] Pairing recovery access point disabled.");
}
}  // namespace

bool wifiProvisioningClearSavedCredentials() {
  Preferences preferences;
  if (!preferences.begin(WIFI_CONFIG_NAMESPACE, false)) {
    Serial.println("[WiFi] Could not open saved Wi-Fi settings for reset.");
    return false;
  }

  const bool ssidRemoved = preferences.remove(WIFI_SSID_KEY);
  const bool passwordRemoved = preferences.remove(WIFI_PASSWORD_KEY);
  preferences.end();
  Serial.printf("[WiFi] Saved credentials cleared; SSID=%s, password=%s\n",
                ssidRemoved ? "removed" : "not found",
                passwordRemoved ? "removed" : "not found");
  return true;
}

void wifiProvisioningRequestSetup() {
  setupStartRequested = true;
}

String wifiProvisioningPairingToken() {
  Preferences preferences;
  if (!preferences.begin(WIFI_CONFIG_NAMESPACE, false)) {
    return "";
  }

  String token = preferences.getString(WIFI_PAIRING_TOKEN_KEY, "");
  bool tokenIsValid = token.length() == 5;
  for (size_t i = 0; tokenIsValid && i < token.length(); ++i) {
    tokenIsValid = isDigit(token[i]);
  }

  if (!tokenIsValid) {
    char tokenBuffer[6];
    snprintf(tokenBuffer, sizeof(tokenBuffer), "%05u",
             static_cast<unsigned int>(esp_random() % 100000));
    token = tokenBuffer;
    preferences.putString(WIFI_PAIRING_TOKEN_KEY, token);
    Serial.printf("[WS] New pairing code (enter in ScanBox profile): %s\n", token.c_str());
  }

  preferences.end();
  return token;
}

void wifiProvisioningBegin() {
  pinMode(BOOT_BUTTON_PIN, INPUT_PULLUP);
  Serial.println("Удерживайте BOOT 3 секунды, чтобы восстановить MAC и код сопряжения.");
  if (!connectToSavedWiFi()) {
    startWiFiProvisioning();
  }
}

void wifiProvisioningLoop() {
  if (setupStartRequested) {
    setupStartRequested = false;
    if (provisioningServerStarted) {
      provisioningServer.stop();
      provisioningServerStarted = false;
    }
    pairingRecoveryMode = false;
    provisioningMode = false;
    WiFi.disconnect(true);
    delay(100);
    startWiFiProvisioning();
    Serial.println("[WiFi] Credentials reset requested remotely; setup AP is active.");
    return;
  }

  if (!provisioningMode && !pairingRecoveryMode && WiFi.status() == WL_CONNECTED) {
    static bool bootButtonPressed = false;
    static bool recoveryTriggered = false;
    static unsigned long bootButtonPressedAt = 0;

    if (digitalRead(BOOT_BUTTON_PIN) == LOW) {
      if (!bootButtonPressed) {
        bootButtonPressed = true;
        recoveryTriggered = false;
        bootButtonPressedAt = millis();
      } else if (!recoveryTriggered && millis() - bootButtonPressedAt >= PAIRING_RECOVERY_HOLD_MS) {
        recoveryTriggered = true;
        startPairingRecovery();
      }
    } else {
      bootButtonPressed = false;
      recoveryTriggered = false;
    }
  }

  if (provisioningMode || pairingRecoveryMode) {
    provisioningServer.handleClient();
  }

  if (pairingRecoveryMode && millis() - pairingRecoveryStartedAt >= PAIRING_RECOVERY_TIMEOUT_MS) {
    stopPairingRecovery();
  }
}
