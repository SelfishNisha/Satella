#include "pixelScannerInternal.h"

#include <new>

/**
 * @param scanner Scanner handle to initialize.
 * @return True when the scanner state is available.
 */
bool initializePixelScanner(PixelScanner& scanner) {
  if (scanner.internal) return true;
  // Use physical desktop coordinates so they match DXGI and GDI capture bounds.
  setPhysicalDpiAwareness();
  scanner.internal = new (std::nothrow) PixelScannerInternal();
  return scanner.internal != nullptr;
}
