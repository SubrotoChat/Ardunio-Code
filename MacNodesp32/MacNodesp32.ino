#include <WiFi.h>
#include "nvs_flash.h"
#include "esp_system.h"
#include "esp_mac.h"      // ✅ Required for esp_efuse_mac_get_default()

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Initialize NVS (Wi-Fi storage)
  esp_err_t ret = nvs_flash_init();
  if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
    nvs_flash_erase();
    nvs_flash_init();
  }

  // Start Wi-Fi in STA mode
  WiFi.mode(WIFI_STA);
  delay(100);

  // Try Wi-Fi MAC
  Serial.print("ESP32 MAC Address (WiFi): ");
  Serial.println(WiFi.macAddress());

  // Try efuse (hardware) MAC
  uint8_t mac[6];
  esp_efuse_mac_get_default(mac);
  Serial.printf("Base MAC Address (efuse): %02X:%02X:%02X:%02X:%02X:%02X\n",
                mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
}

void loop() {}
