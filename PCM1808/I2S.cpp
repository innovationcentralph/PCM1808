#include "I2S.h"
#include <esp_err.h>

static inline i2s_comm_format_t pick_comm_format()
{
  return (BUS_FORMAT == BusFmt::I2S_STD)
      ? (i2s_comm_format_t)I2S_COMM_FORMAT_STAND_I2S     // FMT=LOW (default)
      : (i2s_comm_format_t)I2S_COMM_FORMAT_STAND_MSB;    // FMT=HIGH (left-justified)
}

void I2S_Init()
{
  // Mono-left DMA: one 32-bit word per sample from the left slot.
  i2s_config_t cfg = {
      .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX),
      .sample_rate = SAMPLE_RATE,
      .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,          // 24-bit in 32-bit container
      .channel_format = I2S_CHANNEL_FMT_ONLY_LEFT,           // MONO DMA
      .communication_format = pick_comm_format(),
      .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
      .dma_buf_count = 16,
      .dma_buf_len   = 128,
      .use_apll = true,                                      // stable audio PLL
      .tx_desc_auto_clear = false,
      .fixed_mclk = SAMPLE_RATE * 256                        // 12.288 MHz @ 48k
  };

  i2s_pin_config_t pins = {
      .mck_io_num   = I2S_PIN_MCLK,
      .bck_io_num   = I2S_PIN_BCK,
      .ws_io_num    = I2S_PIN_LRCK,
      .data_out_num = I2S_PIN_DOUT,
      .data_in_num  = I2S_PIN_DIN
  };

  ESP_ERROR_CHECK(i2s_driver_install(I2S_NUM_0, &cfg, 0, nullptr));
  ESP_ERROR_CHECK(i2s_set_pin(I2S_NUM_0, &pins));

  // Peripheral mono clocking
  ESP_ERROR_CHECK(i2s_set_clk(I2S_NUM_0, SAMPLE_RATE, I2S_BITS_PER_SAMPLE_32BIT, I2S_CHANNEL_MONO));

  i2s_zero_dma_buffer(I2S_NUM_0);
}

int I2S_Read(void *data, size_t num_bytes)
{
  size_t br = 0;
  esp_err_t err = i2s_read(I2S_NUM_0, data, num_bytes, &br, portMAX_DELAY);
  if (err != ESP_OK) return 0;
  return (int)br;
}
