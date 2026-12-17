#include "pixelScannerInternal.h"

#include <cstdlib>

/**
 * @param actual Pixel RGB color read from the capture.
 * @param target RGB color to compare against.
 * @param tolerance Maximum allowed difference for each channel.
 * @return True when every channel is within tolerance.
 */
bool colorMatches(PixelColor actual, PixelColor target, int tolerance) {
  return std::abs(static_cast<int>(actual.r) - target.r) <= tolerance &&
         std::abs(static_cast<int>(actual.g) - target.g) <= tolerance &&
         std::abs(static_cast<int>(actual.b) - target.b) <= tolerance;
}
