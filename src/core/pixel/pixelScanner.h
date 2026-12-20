#pragma once

#include <Windows.h>
#include <cstdint>
#include <vector>

struct PixelColor {
  // Color channels are stored as 8-bit RGB values.
  std::uint8_t r = 0;
  std::uint8_t g = 0;
  std::uint8_t b = 0;
};

struct PixelImage {
  // Screen-space origin and dimensions of the captured pixel buffer.
  int x = 0;
  int y = 0;
  int width = 0;
  int height = 0;
  std::vector<PixelColor> pixels;
};

struct PixelScannerInternal;
// Reuse this handle across captures to keep the DXGI output resources alive.
struct PixelScanner {
  PixelScannerInternal* internal = nullptr;
};

bool initializePixelScanner(PixelScanner& scanner);
void releasePixelScanner(PixelScanner& scanner);
bool capturePixels(PixelScanner& scanner, const RECT& screenRect, PixelImage& image);
bool getPixel(PixelScanner& scanner, int screenX, int screenY, PixelColor& color);
bool findColor(PixelScanner& scanner, const RECT& screenRect, PixelColor target, int tolerance, POINT& point);
bool getFocusedWindowCenter(POINT& center);
PixelScanner getPixelScanner();