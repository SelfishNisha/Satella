#include "pixelScanner.h"

#include <limits>

/**
 * @param scanner Scanner handle reused for the capture.
 * @param screenX Physical desktop x-coordinate.
 * @param screenY Physical desktop y-coordinate.
 * @param color Receives the pixel's RGB value.
 * @return True when the requested pixel is read successfully.
 */
bool getPixel(PixelScanner& scanner, int screenX, int screenY,
              PixelColor& color) {
  if (screenX == (std::numeric_limits<int>::max)() ||
      screenY == (std::numeric_limits<int>::max)()) {
    return false;
  }

  // Capture a one-pixel rectangle at the requested screen coordinate.
  PixelImage image;
  if (!capturePixels(scanner, RECT{screenX, screenY, screenX + 1, screenY + 1},
                     image) ||
      image.pixels.empty()) {
    return false;
  }
  color = image.pixels[0];
  return true;
}
