#pragma once
#include <Arduino.h>
#include "driver/i2s.h"

// ===== User Config =====
#define SAMPLE_RATE   (48000)   // Use 48000 first (clean clocks). 44100 also works on many boards.

// If your PCM1808 FMT pin is HIGH, switch this to LEFT_JUSTIFIED.
enum class BusFmt { I2S_STD, LEFT_JUSTIFIED };
#define BUS_FORMAT    BusFmt::I2S_STD

// Pins per your wiring (PCM1808 breakout → ESP32):
// SCKI/MCLK -> GPIO0
// BCK       -> GPIO2
// LRCK/WS   -> GPIO15
// DOUT      -> GPIO16 (into ESP32)
#define I2S_PIN_MCLK  (0)
#define I2S_PIN_BCK   (2)
#define I2S_PIN_LRCK  (15)
#define I2S_PIN_DIN   (16)
#define I2S_PIN_DOUT  (-1)  // not used (we only record)

// Init + blocking read
void I2S_Init();
int  I2S_Read(void *data, size_t num_bytes);
