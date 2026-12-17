#include "pixelScannerInternal.h"

/** Set process DPI awareness so screen coordinates use physical pixels. */
void setPhysicalDpiAwareness() {
  SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
}
