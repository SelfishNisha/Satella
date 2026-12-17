#include "pixelScannerInternal.h"

#include <algorithm>

/**
 * @param a First screen rectangle.
 * @param b Second screen rectangle.
 * @return The overlapping rectangle, or an empty rectangle when disjoint.
 */
RECT intersectRects(const RECT& a, const RECT& b) {
  // Clamp each edge to the shared bounds of both rectangles.
  RECT result{(std::max)(a.left, b.left), (std::max)(a.top, b.top),
              (std::min)(a.right, b.right), (std::min)(a.bottom, b.bottom)};
  if (result.right <= result.left || result.bottom <= result.top) {
    return RECT{0, 0, 0, 0};
  }
  return result;
}
