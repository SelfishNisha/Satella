#include "pixelScannerInternal.h"

#include <limits>

/**
 * @param scanner Scanner handle reused between captures.
 * @param screenRect Physical desktop region to capture.
 * @param image Receives the captured pixels.
 * @return True when either DXGI or GDI captures the requested region.
 */
bool capturePixels(PixelScanner& scanner, const RECT& screenRect,
                   PixelImage& image) {
  // Reset the output and reject invalid or unallocatable capture dimensions.
  setPhysicalDpiAwareness();
  image = PixelImage{};

  const long long width = static_cast<long long>(screenRect.right) -
                          screenRect.left;
  const long long height = static_cast<long long>(screenRect.bottom) -
                           screenRect.top;
  if (width <= 0 || height <= 0 ||
      width > (std::numeric_limits<int>::max)() ||
      height > (std::numeric_limits<int>::max)() ||
      static_cast<unsigned long long>(width * height) >
          static_cast<unsigned long long>(
              (std::numeric_limits<std::size_t>::max)() / sizeof(PixelColor))) {
    return false;
  }

  // Tiny checks (such as the trigger-bot sample area) are much cheaper as a
  // direct BitBlt. The DXGI path refreshes and converts a full display frame
  // even when the caller only needs a handful of pixels.
  constexpr unsigned long long kSmallCapturePixelLimit = 4096;
  if (static_cast<unsigned long long>(width) *
          static_cast<unsigned long long>(height) <=
      kSmallCapturePixelLimit &&
      captureGdi(screenRect, image)) {
    return true;
  }

  // Initialize the reusable scanner state on its first capture.
  if (!scanner.internal && !initializePixelScanner(scanner)) return false;

  // Prefer desktop duplication; use GDI when DXGI cannot cover the full region.
  PixelScannerInternal& state = *scanner.internal;
  if (initializePixelOutputs(state) && captureDxgi(state, screenRect, image)) {
    return true;
  }
  return captureGdi(screenRect, image);
}
