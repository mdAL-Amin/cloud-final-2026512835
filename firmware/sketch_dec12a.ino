
/*
 * ============================================================
 * SenseCloud S19 - Fish Market Cold Storage Monitoring
 * Student: Hossain MD Al Amin
 * Student ID: 2026512835
 * Scenario: S19
 *
 * ESP32-S3 + DHT22 -> Microsoft Azure IoT Hub
 * Protocol: MQTT over TLS (Port 8883)
 * Authentication: SAS Token
 *
 * Telemetry interval: 20 seconds
 * ============================================================
 */

// -------------------- 1. Libraries --------------------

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


// -------------------- 2. Wi-Fi Configuration --------------------

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";


// -------------------- 3. Azure IoT Hub Configuration --------------------

// Replace with the exact Hostname shown in:
// Azure Portal > IoT Hub > Overview

const char* IOT_HUB_HOST =
    "overobot-iot.azure-devices.net";

// Replace with the exact registered device ID shown in:
// Azure Portal > IoT Hub > Devices

const char* DEVICE_ID =
    "st19-2026512835";

// Generate a NEW device primary key in Azure.
// Never publish this key on GitHub.

const char* DEVICE_KEY =
    "Rf6x8i0ZjMB5FRuDtXbbqFrwyR885+uCg2DpMk10B8w=";

const char* SCENARIO = "S19";


// -------------------- 4. DHT22 Configuration --------------------

#define DHTPIN 21
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);


// -------------------- 5. Telemetry Configuration --------------------

// 20 seconds = 20,000 milliseconds

const unsigned long SEND_INTERVAL_MS = 20000;

// SAS token lifetime: 1 hour

const unsigned long SAS_TTL_SECONDS = 3600;

// Reconnection delay

const unsigned long RECONNECT_DELAY_MS = 5000;


// -------------------- 6. Azure Root Certificate --------------------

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


// -------------------- 7. MQTT Configuration --------------------

WiFiClientSecure net;
PubSubClient mqtt(net);

char mqttUsername[200];
char telemetryTopic[200];
char sasToken[400];

unsigned long sasExpiry = 0;
unsigned long lastSendMs = 0;
unsigned long messageCount = 0;


// -------------------- 8. URL Encoding --------------------

void urlEncode(
    const char* input,
    char* output,
    size_t outputSize
) {
    static const char hex[] = "0123456789ABCDEF";

    size_t j = 0;

    for (
        size_t i = 0;
        input[i] != '\0' && j + 4 < outputSize;
        i++
    ) {
        unsigned char c = (unsigned char)input[i];

        if (
            isalnum(c) ||
            c == '-' ||
            c == '_' ||
            c == '.' ||
            c == '~'
        ) {
            output[j++] = c;
        }
        else {
            output[j++] = '%';
            output[j++] = hex[c >> 4];
            output[j++] = hex[c & 0x0F];
        }
    }

    output[j] = '\0';
}


// -------------------- 9. SAS Token Generation --------------------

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

    // Decode Base64 device key

    unsigned char key[64];
    size_t keyLength = 0;

    if (
        mbedtls_base64_decode(
            key,
            sizeof(key),
            &keyLength,
            (const unsigned char*)base64Key,
            strlen(base64Key)
        ) != 0
    ) {
        Serial.println("Device key decoding failed!");
        return false;
    }

    // Generate HMAC-SHA256

    unsigned char hmac[32];

    const mbedtls_md_info_t* md =
        mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);

    if (md == NULL) {
        Serial.println("SHA256 initialization failed!");
        return false;
    }

    if (
        mbedtls_md_hmac(
            md,
            key,
            keyLength,
            (const unsigned char*)stringToSign,
            strlen(stringToSign),
            hmac
        ) != 0
    ) {
        Serial.println("HMAC generation failed!");
        return false;
    }

    // Encode signature using Base64

    unsigned char signatureBase64[64];
    size_t signatureLength = 0;

    if (
        mbedtls_base64_encode(
            signatureBase64,
            sizeof(signatureBase64) - 1,
            &signatureLength,
            hmac,
            sizeof(hmac)
        ) != 0
    ) {
        Serial.println("Signature encoding failed!");
        return false;
    }

    signatureBase64[signatureLength] = '\0';

    char encodedSignature[150];

    urlEncode(
        (const char*)signatureBase64,
        encodedSignature,
        sizeof(encodedSignature)
    );

    // Build SAS token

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


// -------------------- 10. Wi-Fi Connection --------------------

bool connectWiFi() {

    Serial.printf(
        "Connecting to Wi-Fi: %s\n",
        WIFI_SSID
    );

    WiFi.mode(WIFI_STA);

    WiFi.begin(
        WIFI_SSID,
        WIFI_PASSWORD
    );

    unsigned long startTime = millis();

    while (
        WiFi.status() != WL_CONNECTED &&
        millis() - startTime < 30000
    ) {
        delay(500);
        Serial.print(".");
    }

    Serial.println();

    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("Wi-Fi connection failed!");
        return false;
    }

    Serial.println("Wi-Fi connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    return true;
}


// -------------------- 11. NTP Time Synchronization --------------------

bool syncTime() {

    configTime(
        0,
        0,
        "pool.ntp.org",
        "time.google.com"
    );

    Serial.print("Synchronizing time");

    unsigned long startTime = millis();

    time_t now = time(nullptr);

    while (
        now < 1700000000 &&
        millis() - startTime < 30000
    ) {
        delay(500);
        Serial.print(".");
        now = time(nullptr);
    }

    Serial.println();

    if (now < 1700000000) {
        Serial.println("NTP time synchronization failed!");
        return false;
    }

    Serial.print("Time synchronized: ");
    Serial.println((unsigned long)now);

    return true;
}


// -------------------- 12. Azure IoT Hub Connection --------------------

bool connectIoTHub() {

    sasExpiry =
        (unsigned long)time(nullptr) + SAS_TTL_SECONDS;

    if (
        !generateSasToken(
            IOT_HUB_HOST,
            DEVICE_ID,
            DEVICE_KEY,
            sasExpiry,
            sasToken,
            sizeof(sasToken)
        )
    ) {
        Serial.println("SAS token generation failed!");
        return false;
    }

    Serial.printf(
        "Connecting to Azure IoT Hub: %s\n",
        IOT_HUB_HOST
    );

    if (
        mqtt.connect(
            DEVICE_ID,
            mqttUsername,
            sasToken
        )
    ) {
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
            "Authentication failed. Check hostname, device ID and key."
        );
    }
    else if (state == -2) {
        Serial.println(
            "Network or TLS connection failed."
        );
    }

    return false;
}


// -------------------- 13. Send Telemetry --------------------

bool sendTelemetry() {

    if (!mqtt.connected()) {
        Serial.println("MQTT is disconnected. Message not sent.");
        return false;
    }

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (
        isnan(temperature) ||
        isnan(humidity)
    ) {
        Serial.println("DHT22 sensor reading failed!");
        return false;
    }

    unsigned long currentTimestamp =
        (unsigned long)time(nullptr);

    unsigned long nextMessageCount =
        messageCount + 1;

    char payload[300];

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
        nextMessageCount,
        currentTimestamp
    );

    Serial.println();
    Serial.println("======================================");

    Serial.printf(
        "Publish attempt: %lu\n",
        currentTimestamp
    );

    Serial.printf(
        "Message number: %lu\n",
        nextMessageCount
    );

    Serial.printf(
        "Temperature: %.2f C\n",
        temperature
    );

    Serial.printf(
        "Humidity: %.2f %%\n",
        humidity
    );

    Serial.println("Sending telemetry to Azure IoT Hub...");

    bool success = mqtt.publish(
        telemetryTopic,
        payload
    );

    if (success) {
        messageCount = nextMessageCount;

        Serial.println("[SENT] MQTT publish accepted by client");
        Serial.println(payload);

        Serial.printf(
            "Next scheduled attempt: approximately %lu seconds\n",
            SEND_INTERVAL_MS / 1000
        );
    }
    else {
        Serial.println("[FAILED] MQTT publish failed!");
        Serial.printf(
            "MQTT state: %d\n",
            mqtt.state()
        );
    }

    Serial.println("======================================");

    return success;
}


// -------------------- 14. Arduino Setup --------------------

void setup() {

    Serial.begin(115200);

    delay(1000);

    Serial.println();
    Serial.println("======================================");
    Serial.println("SenseCloud S19");
    Serial.println("Fish Market Cold Storage Monitoring");
    Serial.println("Student ID: 2026512835");
    Serial.printf("Device ID: %s\n", DEVICE_ID);
    Serial.printf("Telemetry interval: %lu seconds\n",
                  SEND_INTERVAL_MS / 1000);
    Serial.println("======================================");

    // Initialize DHT22

    dht.begin();

    Serial.println("DHT22 initialized.");

    // Connect Wi-Fi

    if (!connectWiFi()) {
        Serial.println("Restarting after Wi-Fi failure...");
        delay(3000);
        ESP.restart();
    }

    // Synchronize time for SAS authentication

    if (!syncTime()) {
        Serial.println("Restarting after NTP failure...");
        delay(3000);
        ESP.restart();
    }

    // Configure MQTT username

    snprintf(
        mqttUsername,
        sizeof(mqttUsername),
        "%s/%s/?api-version=2021-04-12",
        IOT_HUB_HOST,
        DEVICE_ID
    );

    // Configure telemetry topic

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

    mqtt.setBufferSize(1024);
    mqtt.setKeepAlive(60);
    mqtt.setSocketTimeout(15);

    Serial.println("MQTT configuration completed.");
    Serial.println("Ready to connect to Azure IoT Hub.");
}


// -------------------- 15. Main Loop --------------------

void loop() {

    // Check Wi-Fi connection

    if (WiFi.status() != WL_CONNECTED) {

        Serial.println("Wi-Fi disconnected!");

        mqtt.disconnect();

        if (!connectWiFi()) {
            delay(RECONNECT_DELAY_MS);
            return;
        }

        if (!syncTime()) {
            delay(RECONNECT_DELAY_MS);
            return;
        }
    }

    // Renew SAS token before expiration

    if (
        mqtt.connected() &&
        (unsigned long)time(nullptr) > sasExpiry - 300
    ) {
        Serial.println("SAS token expiring. Reconnecting...");
        mqtt.disconnect();
    }

    // Connect to Azure IoT Hub if disconnected

    if (!mqtt.connected()) {

        if (!connectIoTHub()) {
            delay(RECONNECT_DELAY_MS);
            return;
        }

        // Send the first message after connection
        // Do not wait another 20 seconds.

        lastSendMs = 0;
    }

    // Maintain MQTT connection

    mqtt.loop();

    // Schedule telemetry every 20 seconds

    unsigned long currentTime = millis();

    if (
        lastSendMs == 0 ||
        currentTime - lastSendMs >= SEND_INTERVAL_MS
    ) {

        // Record the attempt time.
        // A failed sensor read will be retried next interval.

        lastSendMs = currentTime;

        sendTelemetry();
    }

    // Keep the loop responsive

    delay(5);
}
