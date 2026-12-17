#include "pixelScannerInternal.h"

/**
 * @param scanner Scanner handle reused for the capture.
 * @param screenRect Physical desktop region to search.
 * @param target RGB color to find.
 * @param tolerance Maximum difference allowed for each RGB channel.
 * @param point Receives the first match's physical desktop coordinates.
 * @return True when a matching pixel is found.
 */
bool findColor(PixelScanner& scanner, const RECT& screenRect,
               PixelColor target, int tolerance, POINT& point) {
  // Use an invalid coordinate unless a match is found.
  point = POINT{-1, -1};
  if (tolerance < 0) return false;

  PixelImage image;
  if (!capturePixels(scanner, screenRect, image)) return false;
  // Search from top to bottom and left to right, returning the first match.
  for (int y = 0; y < image.height; ++y) {
    for (int x = 0; x < image.width; ++x) {
      const PixelColor& pixel =
          image.pixels[static_cast<std::size_t>(y) * image.width + x];
      if (colorMatches(pixel, target, tolerance)) {
        point = POINT{image.x + x, image.y + y};
        return true;
      }
    }
  }
  return false;
}
