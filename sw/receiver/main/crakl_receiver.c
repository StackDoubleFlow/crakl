#include <stdio.h>
#include <math.h>
#include "driver/i2s_std.h"

#define SAMPLE_RATE 48000
#define TONE_FREQ   1000
#define NUM_FRAMES  (SAMPLE_RATE / TONE_FREQ)

void app_main(void) {
    printf("hello world\n");

    i2s_chan_handle_t tx_handle;
    i2s_chan_config_t chan_cfg = I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_AUTO, I2S_ROLE_MASTER);
    i2s_new_channel(&chan_cfg, &tx_handle, NULL);

    i2s_std_config_t std_cfg = {
        .clk_cfg = I2S_STD_CLK_DEFAULT_CONFIG(48000),
        .slot_cfg = I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_STEREO),
        .gpio_cfg = {
            .mclk = I2S_GPIO_UNUSED,
            .bclk = GPIO_NUM_6,
            .ws = GPIO_NUM_7,
            .dout = GPIO_NUM_8,
            .din = I2S_GPIO_UNUSED,
            .invert_flags = {
                .mclk_inv = false,
                .bclk_inv = false,
                .ws_inv = false,
            },
        },
    };

    /* Initialize the channel */
    i2s_channel_init_std_mode(tx_handle, &std_cfg);

    int32_t w_buf[NUM_FRAMES * 2];

    for (int i = 0; i < NUM_FRAMES; i++) {
        int32_t sample = (int32_t)(
            0x40000000 * sin(2.0 * M_PI * i / NUM_FRAMES)
        );

        w_buf[2 * i]     = sample; // Left
        w_buf[2 * i + 1] = sample; // Right
    }

    size_t w_bytes = sizeof(w_buf);

    /* (Optional) Preload the data before enabling the TX channel, so that the valid data can be transmitted immediately */
    while (w_bytes == sizeof(w_buf)) {
        /* Here we load the target buffer repeatedly, until all the DMA buffers are preloaded */
        ESP_ERROR_CHECK(i2s_channel_preload_data(tx_handle, w_buf, sizeof(w_buf), &w_bytes));
    }

    /* Enable the TX channel */
    ESP_ERROR_CHECK(i2s_channel_enable(tx_handle));
    while (1) {
        /* Write i2s data */
        if (i2s_channel_write(tx_handle, w_buf, sizeof(w_buf), &w_bytes, 1000) == ESP_OK) {
            // printf("Write Task: i2s write %d bytes\n", w_bytes);
        } else {
            printf("Write Task: i2s write failed\n");
        }
        // vTaskDelay(pdMS_TO_TICKS(200));
    }
}
