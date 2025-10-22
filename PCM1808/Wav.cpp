#include "Wav.h"

void CreateWavHeader(uint8_t* h, uint32_t dataBytes, uint32_t sampleRate)
{
  const uint16_t numChannels   = 1;
  const uint16_t bitsPerSample = 16;
  const uint16_t blockAlign    = numChannels * (bitsPerSample / 8);
  const uint32_t byteRate      = sampleRate * blockAlign;

  // "RIFF"
  h[0]='R'; h[1]='I'; h[2]='F'; h[3]='F';
  uint32_t fileSizeMinus8 = dataBytes + 44 - 8;
  h[4]= fileSizeMinus8 & 0xFF; h[5]=(fileSizeMinus8>>8)&0xFF; h[6]=(fileSizeMinus8>>16)&0xFF; h[7]=(fileSizeMinus8>>24)&0xFF;

  // "WAVEfmt "
  h[8]='W'; h[9]='A'; h[10]='V'; h[11]='E';
  h[12]='f'; h[13]='m'; h[14]='t'; h[15]=' ';
  uint32_t fmtChunkSize = 16;
  h[16]= fmtChunkSize & 0xFF; h[17]=(fmtChunkSize>>8)&0xFF; h[18]=(fmtChunkSize>>16)&0xFF; h[19]=(fmtChunkSize>>24)&0xFF;

  uint16_t audioFormat = 1; // PCM
  h[20]= audioFormat & 0xFF; h[21]=(audioFormat>>8)&0xFF;

  h[22]= numChannels & 0xFF; h[23]=(numChannels>>8)&0xFF;

  h[24]= sampleRate & 0xFF; h[25]=(sampleRate>>8)&0xFF; h[26]=(sampleRate>>16)&0xFF; h[27]=(sampleRate>>24)&0xFF;

  h[28]= byteRate & 0xFF; h[29]=(byteRate>>8)&0xFF; h[30]=(byteRate>>16)&0xFF; h[31]=(byteRate>>24)&0xFF;

  h[32]= blockAlign & 0xFF; h[33]=(blockAlign>>8)&0xFF;

  h[34]= bitsPerSample & 0xFF; h[35]=(bitsPerSample>>8)&0xFF;

  // "data"
  h[36]='d'; h[37]='a'; h[38]='t'; h[39]='a';
  h[40]= dataBytes & 0xFF; h[41]=(dataBytes>>8)&0xFF; h[42]=(dataBytes>>16)&0xFF; h[43]=(dataBytes>>24)&0xFF;
}
