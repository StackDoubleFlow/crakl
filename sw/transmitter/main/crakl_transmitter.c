#include <stdio.h>
#include <string.h>
#include "esp_wifi.h"
#include "../../common/common.h"

void wifi_init_softap() {
    printf("Initializing wifi softap...\n");
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    wifi_config_t wifi_config = {
        .ap = {
            .ssid = CRAKL_WIFI_SSID,
            .ssid_len = strlen(CRAKL_WIFI_SSID),
            .channel = CRAKL_WIFI_CHANNEL,
            .password = CRAKL_WIFI_PASS,
            .max_connection = 1,
            .authmode = WIFI_AUTH_OPEN,
        }
    };

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_start());
    printf("Wifi initialization complete!\n");
}

void app_main() {
    printf("hello world!\n");

    wifi_init_softap();
}
