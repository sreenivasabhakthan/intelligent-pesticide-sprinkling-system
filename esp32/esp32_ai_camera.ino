#include "esp_camera.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// ================= CAMERA MODEL =================
#define CAMERA_MODEL_AI_THINKER
#include "camera_pins.h"

// ================= WIFI =================
const char* ssid = "SB";
const char* password = "123456789";

// ================= AI SERVER =================
const char* serverName = "http://10.201.249.150:5000/predict";

// ================= RELAY =================
#define RELAY_PIN 12
unsigned long lastSprayTime = 0;
unsigned long sprayCooldown = 1800000; // 30 minutes

void startCameraServer();  // from CameraWebServer example

// ==================================================

void setup() {

  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);

  // Camera Configuration
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_QVGA;
  config.jpeg_quality = 12;
  config.fb_count = 2;

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera Init Failed");
    return;
  }

  // WiFi
  WiFi.begin(ssid, password);
  WiFi.setSleep(false);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");

  startCameraServer();  // Live stream server

  Serial.print("Live Stream: http://");
  Serial.println(WiFi.localIP());

  Serial.println("Type 'scan' in Serial Monitor to analyze leaf.");
}

// ==================================================

void loop() {

  if (Serial.available()) {

    String command = Serial.readStringUntil('\n');
    command.trim();

    if (command.equalsIgnoreCase("scan")) {

      Serial.println("Capturing image for AI analysis...");

      camera_fb_t * fb = esp_camera_fb_get();
      if (!fb) {
        Serial.println("Camera capture failed");
        return;
      }

      HTTPClient http;
      http.begin(serverName);
      http.addHeader("Content-Type", "image/jpeg");

      int httpResponseCode = http.POST(fb->buf, fb->len);

      if (httpResponseCode > 0) {

        String response = http.getString();
        Serial.println("AI Response:");
        Serial.println(response);

        StaticJsonDocument<256> doc;
        DeserializationError error = deserializeJson(doc, response);

        if (!error) {

          int severity = doc["severity_level"];

          if (severity >= 2) {

            unsigned long currentTime = millis();

            if (currentTime - lastSprayTime >= sprayCooldown) {

              Serial.println("Spraying pesticide...");
              digitalWrite(RELAY_PIN, HIGH);
              delay(5000);
              digitalWrite(RELAY_PIN, LOW);

              lastSprayTime = currentTime;

            } else {
              Serial.println("Cooldown active. Not spraying.");
            }

          } else {
            Serial.println("Leaf healthy or mild. No spray.");
          }

        } else {
          Serial.println("JSON Parse Error");
        }

      } else {
        Serial.print("HTTP Error: ");
        Serial.println(httpResponseCode);
      }

      http.end();
      esp_camera_fb_return(fb);
    }
  }
}