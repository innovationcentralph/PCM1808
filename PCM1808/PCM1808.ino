
#include <Arduino.h>
#include <FS.h>
#include <SD.h>
#include "I2S.h"
#include "Wav.h"

// ---- SD SPI pins (match your wiring) ----
#define SD_SCK   18
#define SD_MISO  19
#define SD_MOSI  23
#define SD_CS    5

// ===== Recording config =====
static const int   RECORD_TIME_SEC = 5;
static const int   BYTES_PER_SAMPLE_16 = 2;               // 16-bit mono
static const size_t COMM_BYTES = 8192;                    // multiple of 4 (one 32-bit per sample)
static uint8_t  commBuf[COMM_BYTES];                      // raw I2S (mono-left: 4 bytes/sample)
static int16_t  pcm16[COMM_BYTES / 4];                    // one int16 output per 32-bit input

static uint8_t header44[44];
static File file;

static inline int16_t pack24to16(int32_t s32)
{
  // PCM1808 gives 24-bit MSB-aligned in 32-bit container.
  // Drop 8 LSBs, then to 16-bit (preserve sign).
  int32_t s24 = (s32 >> 8);
  return (int16_t)(s24 >> 8);
}

static void recordOnce(const String& path)
{
  const uint32_t totalDataBytes = (uint32_t)RECORD_TIME_SEC * SAMPLE_RATE * BYTES_PER_SAMPLE_16;
  CreateWavHeader(header44, totalDataBytes, SAMPLE_RATE);

  SD.remove(path);
  file = SD.open(path.c_str(), FILE_WRITE);
  if (!file) {
    Serial.println("[SD] open failed");
    return;
  }
  file.write(header44, 44);

  uint32_t written = 0;
  while (written < totalDataBytes) {
    int got = I2S_Read(commBuf, COMM_BYTES);
    if (got <= 0) continue;

    // Each sample: 4 bytes (mono, left lane only)
    int samples = got / 4;
    int32_t *p32 = (int32_t*)commBuf;

    size_t outN = 0;
    for (int i = 0; i < samples; ++i) {
      pcm16[outN++] = pack24to16(p32[i]);
    }

    size_t toWrite = outN * sizeof(int16_t);
    if (written + toWrite > totalDataBytes) {
      toWrite = totalDataBytes - written;
    }

    file.write((uint8_t*)pcm16, toWrite);
    written += toWrite;
  }

  file.close();
  Serial.println("[REC] finish");
}

void setup()
{
  Serial.begin(115200);
  delay(150);
  Serial.println("\n[start] PCM1808 mono-left (48k, 24->16) APLL+MCLK");

  // SD init
  SPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS)) {
    Serial.println("[SD] begin failed");
  } else {
    Serial.println("[SD] OK");
  }

  // I2S init
  I2S_Init();
  Serial.printf("[I2S] %s, SR=%u, ONLY_LEFT, MCLK=GPIO0\n",
                (BUS_FORMAT==BusFmt::I2S_STD?"I2S":"Left-Justified"),
                (unsigned)SAMPLE_RATE);
}

static int fileCount = 0;

void loop()
{
  String name = String("/sound_") + fileCount + ".wav";
  Serial.printf("[REC] Writing %s ...\n", name.c_str());
  recordOnce(name);
  fileCount++;
  delay(1200);
}
