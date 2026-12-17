#include "pixelScannerInternal.h"

/**
 * @param scanner Scanner handle whose display resources should be released.
 */
void releasePixelScanner(PixelScanner& scanner) {
  if (!scanner.internal) return;

  // Release COM objects owned by each output before deleting scanner state.
  for (const auto& output : scanner.internal->outputs) {
    releasePixelOutput(*output);
  }
  delete scanner.internal;
  scanner.internal = nullptr;
}
