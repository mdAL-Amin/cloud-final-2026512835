
/*
 * ============================================================
 * SenseCloud - Fish Market Cold Storage
 * Student: Hossain MD Al Amin
 * Student ID: 2026512835
 * Scenario: S19
 *
 * ESP32-S3 + DHT22 -> Azure IoT Hub
 *
 * Protocol: MQTT over TLS (Port 8883)
 * Authentication: SAS Token
 *
 * Sensor: DHT22
 * Sending interval: 20 seconds
 * ============================================================
 */

// -------------------- Libraries --------------------

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <time.h>
#include <ctype.h>
#include <string.h>
#include <stdio.h>

#include "mbedtls/md.h"
#include "mbedtls/base64.h"


// -------------------- 1. Wi-Fi Configuration --------------------

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";


// -------------------- 2. Azure IoT Hub Configuration --------------------

// Azure Portal > IoT Hub > Overview > Hostname

const char* IOT_HUB_HOST =
    "overobot-iot.azure-devices.net";

// Azure Portal > IoT Hub > Devices
// Register this exact device ID.

const char* DEVICE_ID = "st19-2026512835";

const char* SCENARIO = "S19";

// IMPORTANT:
// Generate a NEW device key in Azure.
// Do not reuse the key you previously shared.

const char* DEVICE_KEY = "Rf6x8i0ZjMB5FRuDtXbbqFrwyR885+uCg2DpMk10B8w=";


// -------------------- 3. Sensor Configuration --------------------

#define DHTPIN 21
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);


// -------------------- 4. Sending Configuration --------------------

const unsigned long SEND_INTERVAL_MS = 20000;

const unsigned long SAS_TTL_SECONDS = 3600;


// -------------------- 5. Azure Root Certificate --------------------

static const char ROOT_CA[] = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDjjCCAnagAwIBAgIQAzrx5qcRqaC7KGSxHQn65TANBgkqhkiG9w0BAQsFADBh
MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3
d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBH
MjAeFw0xMzA4MDExMjAwMDBaFw0zODAxMTUxMjAwMDBaMGExCzAJBgNVBAYTAlVT
MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j
b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IEcyMIIBIjANBgkqhkiG
9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuzfNNNx7a8myaJCtSnX/RrohCgiN9RlUyfuI
2/Ou8jqJkTx65qsGGmvPrC3oXgkkRLpimn7Wo6h+4FR1IAWsULecYxpsMNzaHxmx
1x7e/dfgy5SDN67sH0NO3Xss0r0upS/kqbitOtSZpLYl6ZtrAGCSYP9PIUkY92eQ
q2EGnI/yuum06ZIya7XzV+hdG82MHauVBJVJ8zUtluNJbd134/tJS7SsVQepj5Wz
tCO7TG1F8PapspUwtP1MVYwnSlcUfIKdzXOS0xZKBgyMUNGPHgm+F6HmIcr9g+UQ
vIOlCsRnKPZzFBQ9RnbDhxSJITRNrw9FDKZJobq7nMWxM4MphQIDAQABo0IwQDAP
BgNVHRMBAf8EBTADAQH/MA4GA1UdDwEB/wQEAwIBhjAdBgNVHQ4EFgQUTiJUIBiV
5uNu5g/6+rkS7QYXjzkwDQYJKoZIhvcNAQELBQADggEBAGBnKJRvDkhj6zHd6mcY
1Yl9PMWLSn/pvtsrF9+wX3N3KjITOYFnQoQj8kVnNeyIv/iPsGEMNKSuIEyExtv4
NeF22d+mQrvHRAiGfzZ0JFrabA0UWTW98kndth/Jsw1HKj2ZL7tcu7XUIOGZX1NG
Fdtom/DzMNU+MeKNhJ7jitralj41E6Vf8PlwUHBHQRFXGU7Aj64GxJUTFy8bJZ91
8rGOmaFvE7FBcf6IKshPECBV1/MUReXgRPTqh5Uykw7+U0b6LJ3/iyK5S9kJRaTe
pLiaWN0bfVKfjllDiIGknibVb63dDcY3fe0Dkhvld1927jyNxF1WW6LZZm6zNTfl
MrY=
-----END CERTIFICATE-----
)EOF";


// -------------------- 6. MQTT Configuration --------------------

WiFiClientSecure net;

PubSubClient mqtt(net);

char mqttUsername[200];

char telemetryTopic[200];

char sasToken[400];

unsigned long sasExpiry = 0;

unsigned long lastSendMs = 0;

unsigned long messageCount = 0;


// -------------------- 7. URL Encoding --------------------

void urlEncode(
    const char* input,
    char* output,
    size_t outputSize
) {

  static const char hex[] = "0123456789ABCDEF";

  size_t j = 0;

  for (size_t i = 0;
       input[i] != '\0' && j + 4 < outputSize;
       i++) {

    unsigned char c = (unsigned char)input[i];

    if (isalnum(c) ||
        c == '-' ||
        c == '_' ||
        c == '.' ||
        c == '~') {

      output[j++] = c;

    } else {

      output[j++] = '%';

      output[j++] = hex[c >> 4];

      output[j++] = hex[c & 0x0F];
    }
  }

  output[j] = '\0';
}


// -------------------- 8. SAS Token Generation --------------------

bool generateSasToken(
    const char* host,
    const char* deviceId,
    const char* base64Key,
    unsigned long expiry,
    char* output,
    size_t outputSize
) {

  char resourceUri[160];

  snprintf(
      resourceUri,
      sizeof(resourceUri),
      "%s/devices/%s",
      host,
      deviceId
  );

  char encodedUri[256];

  urlEncode(
      resourceUri,
      encodedUri,
      sizeof(encodedUri)
  );

  char stringToSign[300];

  snprintf(
      stringToSign,
      sizeof(stringToSign),
      "%s\n%lu",
      encodedUri,
      expiry
  );

  // Decode Azure device key

  unsigned char key[64];

  size_t keyLength = 0;

  if (mbedtls_base64_decode(
          key,
          sizeof(key),
          &keyLength,
          (const unsigned char*)base64Key,
          strlen(base64Key)
      ) != 0) {

    return false;
  }

  // Calculate HMAC-SHA256

  unsigned char hmac[32];

  const mbedtls_md_info_t* md =
      mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);

  if (md == NULL) {
    return false;
  }

  if (mbedtls_md_hmac(
          md,
          key,
          keyLength,
          (const unsigned char*)stringToSign,
          strlen(stringToSign),
          hmac
      ) != 0) {

    return false;
  }

  // Encode signature using Base64

  unsigned char signatureBase64[64];

  size_t signatureLength = 0;

  if (mbedtls_base64_encode(
          signatureBase64,
          sizeof(signatureBase64),
          &signatureLength,
          hmac,
          sizeof(hmac)
      ) != 0) {

    return false;
  }

  signatureBase64[signatureLength] = '\0';

  char encodedSignature[150];

  urlEncode(
      (const char*)signatureBase64,
      encodedSignature,
      sizeof(encodedSignature)
  );

  // Construct SAS token

  int result = snprintf(
      output,
      outputSize,
      "SharedAccessSignature sr=%s&sig=%s&se=%lu",
      encodedUri,
      encodedSignature,
      expiry
  );

  return result > 0 && (size_t)result < outputSize;
}


// -------------------- 9. Wi-Fi Connection --------------------

void connectWiFi() {

  Serial.printf(
      "Connecting to Wi-Fi: %s\n",
      WIFI_SSID
  );

  WiFi.mode(WIFI_STA);

  WiFi.begin(
      WIFI_SSID,
      WIFI_PASSWORD
  );

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);

    Serial.print(".");
  }

  Serial.println();

  Serial.println("Wi-Fi connected!");

  Serial.print("IP Address: ");

  Serial.println(WiFi.localIP());
}


// -------------------- 10. NTP Time Synchronization --------------------

void syncTime() {

  configTime(
      0,
      0,
      "pool.ntp.org",
      "time.google.com"
  );

  Serial.print("Synchronizing time");

  time_t now = time(nullptr);

  while (now < 1700000000) {

    delay(500);

    Serial.print(".");

    now = time(nullptr);
  }

  Serial.println();

  Serial.print("Time synchronized: ");

  Serial.println((unsigned long)now);
}


// -------------------- 11. Azure IoT Hub Connection --------------------

bool connectIoTHub() {

  sasExpiry =
      (unsigned long)time(nullptr) + SAS_TTL_SECONDS;

  if (!generateSasToken(
          IOT_HUB_HOST,
          DEVICE_ID,
          DEVICE_KEY,
          sasExpiry,
          sasToken,
          sizeof(sasToken)
      )) {

    Serial.println("SAS token generation failed!");

    return false;
  }

  Serial.printf(
      "Connecting to Azure IoT Hub: %s\n",
      IOT_HUB_HOST
  );

  if (mqtt.connect(
          DEVICE_ID,
          mqttUsername,
          sasToken
      )) {

    Serial.println("Azure IoT Hub connected!");

    return true;
  }

  int state = mqtt.state();

  Serial.printf(
      "MQTT connection failed. State: %d\n",
      state
  );

  if (state == 5 || state == 4) {

    Serial.println(
        "Authentication failed. Check device ID and key."
    );

  } else if (state == -2) {

    Serial.println(
        "Network or TLS connection failed."
    );
  }

  return false;
}


// -------------------- 12. Send Telemetry --------------------

void sendTelemetry() {

  float temperature = dht.readTemperature();

  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("DHT22 sensor reading failed!");

    return;
  }

  messageCount++;

  char payload[250];

  snprintf(
      payload,
      sizeof(payload),

      "{\"deviceId\":\"%s\","
      "\"scenario\":\"%s\","
      "\"temperature\":%.2f,"
      "\"humidity\":%.2f,"
      "\"msgCount\":%lu,"
      "\"timestamp\":%lu}",

      DEVICE_ID,
      SCENARIO,
      temperature,
      humidity,
      messageCount,
      (unsigned long)time(nullptr)
  );

  bool success = mqtt.publish(
      telemetryTopic,
      payload
  );

  Serial.println("--------------------------------");

  Serial.printf(
      "[%s] Telemetry message\n",
      success ? "SENT" : "FAILED"
  );

  Serial.println(payload);

  Serial.printf(
      "Message count: %lu\n",
      messageCount
  );

  Serial.println("--------------------------------");
}


// -------------------- 13. Arduino Setup --------------------

void setup() {

  Serial.begin(115200);

  delay(1000);

  Serial.println();

  Serial.println("======================================");

  Serial.println("SenseCloud: Fish Market Cold Storage");

  Serial.println("Student ID: 2026512835");

  Serial.println("Scenario: S19");

  Serial.println("Device ID: s19-2026512835");

  Serial.println("======================================");

  // Initialize DHT22

  dht.begin();

  Serial.println("DHT22 initialized");

  // Connect Wi-Fi

  connectWiFi();

  // Synchronize real time for SAS token

  syncTime();

  // Configure MQTT username

  snprintf(
      mqttUsername,
      sizeof(mqttUsername),
      "%s/%s/?api-version=2021-04-12",
      IOT_HUB_HOST,
      DEVICE_ID
  );

  // Configure Azure IoT Hub telemetry topic

  snprintf(
      telemetryTopic,
      sizeof(telemetryTopic),
      "devices/%s/messages/events/$.ct=application%%2Fjson&$.ce=utf-8",
      DEVICE_ID
  );

  // Configure TLS certificate

  net.setCACert(ROOT_CA);

  // Configure MQTT server

  mqtt.setServer(
      IOT_HUB_HOST,
      8883
  );

  // Increase MQTT packet buffer for SAS token

  mqtt.setBufferSize(1024);

  mqtt.setKeepAlive(60);

  Serial.println("MQTT configuration completed");

  Serial.println("Ready to connect to Azure IoT Hub");
}


// -------------------- 14. Main Loop --------------------

void loop() {

  // Check Wi-Fi connection

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("Wi-Fi disconnected!");

    connectWiFi();

    // Re-sync time after network reconnection

    syncTime();
  }

  // Renew SAS token before expiry

  if (mqtt.connected() &&
      (unsigned long)time(nullptr) > sasExpiry - 300) {

    Serial.println(
        "SAS token expiring. Reconnecting..."
    );

    mqtt.disconnect();
  }

  // Connect only when MQTT is disconnected

  if (!mqtt.connected()) {

    if (!connectIoTHub()) {

      delay(5000);

      return;
    }
  }

  // Maintain MQTT connection

  mqtt.loop();

  // Send telemetry every 20 seconds

  unsigned long currentTime = millis();

  if (lastSendMs == 0 ||
      currentTime - lastSendMs >= SEND_INTERVAL_MS) {

    lastSendMs = currentTime;

    sendTelemetry();
  }
}
