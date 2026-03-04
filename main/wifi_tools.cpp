#include "wifi_tools.h"
#include "esp_wifi.h"
#include <esp_err.h>
#include "nvs_flash.h"

// ===================== WIFI SCAN STORAGE ====================
int scanCount = 0;
String scanSSIDs[64];
String scanBSSIDs[64];
int scanChannels[64];

// ===========================================================
//                    WIFI / NVS INIT HELPERS
// ===========================================================
bool initWiFiMinimal()
{
  esp_err_t err;
  err = nvs_flash_init();
  if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
  {
    nvs_flash_erase();
    err = nvs_flash_init();
  }
  if (err != ESP_OK)
  {
    Serial.printf("nvs_flash_init failed: %d\n", err);
    return false;
  }

  esp_netif_init();
  esp_event_loop_create_default();
  return true;
}

// Configure a minimal AP used for raw TX when attacking
void setAPForAttack(int channel, uint8_t* spoof_mac, const char *apname)
{
  wifi_config_t ap_config = {};
  if (apname)
    strncpy((char *)ap_config.ap.ssid, apname, sizeof(ap_config.ap.ssid) - 1);
  else
    strncpy((char *)ap_config.ap.ssid, "ghost32", sizeof(ap_config.ap.ssid) - 1);

  ap_config.ap.channel = channel;
  ap_config.ap.authmode = WIFI_AUTH_OPEN;
  ap_config.ap.max_connection = 1;
  ap_config.ap.beacon_interval = 60000;

  esp_wifi_set_mode(WIFI_MODE_AP);
  if (spoof_mac != NULL) {
    esp_wifi_set_mac(WIFI_IF_AP, spoof_mac);
  }
  esp_wifi_set_config(WIFI_IF_AP, &ap_config);
  esp_wifi_start();
  esp_wifi_set_promiscuous(true);
  esp_wifi_set_promiscuous_filter(NULL);
}
