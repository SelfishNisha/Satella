#include "pixelScannerInternal.h"

#include <algorithm>
#include <new>
#include <utility>

/**
 * @param scanner Initialized DXGI outputs and cached frames.
 * @param screenRect Physical desktop region to capture.
 * @param image Receives the combined output pixels.
 * @return True when DXGI covers the entire requested region.
 */
bool captureDxgi(PixelScannerInternal& scanner, const RECT& screenRect,
                 PixelImage& image) {
  const int width = screenRect.right - screenRect.left;
  const int height = screenRect.bottom - screenRect.top;
  PixelImage candidate;
  candidate.x = screenRect.left;
  candidate.y = screenRect.top;
  candidate.width = width;
  candidate.height = height;

  // Collect the requested area from every display output it overlaps.
  try {
    candidate.pixels.resize(static_cast<std::size_t>(width) * height);
    std::vector<std::uint8_t> covered(candidate.pixels.size(), 0);

    for (const auto& output : scanner.outputs) {
      const RECT overlap = intersectRects(screenRect, output->desktopRect);
      if (overlap.right <= overlap.left || overlap.bottom <= overlap.top ||
          !refreshOutput(*output)) {
        continue;
      }
      // Copy this output's overlapping pixels into the requested image.
      for (int y = overlap.top; y < overlap.bottom; ++y) {
        const int sourceY = y - output->desktopRect.top;
        const int destinationY = y - screenRect.top;
        for (int x = overlap.left; x < overlap.right; ++x) {
          const int sourceX = x - output->desktopRect.left;
          const int destinationX = x - screenRect.left;
          const std::size_t destination =
              static_cast<std::size_t>(destinationY) * width + destinationX;
          candidate.pixels[destination] =
              output->cachedPixels[static_cast<std::size_t>(sourceY) *
                                       output->width +
                                   sourceX];
          covered[destination] = 1;
        }
      }
    }

    // Let the caller fall back to GDI if any requested pixels are uncovered.
    if (std::all_of(covered.begin(), covered.end(),
                    [](std::uint8_t value) { return value != 0; })) {
      image = std::move(candidate);
      return true;
    }
  } catch (const std::bad_alloc&) {
    return false;
  }
  return false;
}
