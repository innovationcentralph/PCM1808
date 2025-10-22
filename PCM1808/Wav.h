#pragma once
#include <Arduino.h>

// Build a 16-bit PCM WAV header (mono)
void CreateWavHeader(uint8_t* header44,
                     uint32_t dataBytes,
                     uint32_t sampleRate);
