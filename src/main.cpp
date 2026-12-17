#include "core/core.h"
#include "ui/ui.h"
#include "core/pixel/pixelScanner.h"
#include <iostream>

/**
 * @param center Receives the focused window's client-area center in screen coordinates.
 * @return True when a foreground window and its client center are available.
 */
bool getFocusedWindowCenter(POINT& center) {
  HWND window = GetForegroundWindow();
  RECT client{};
  if (!window || !GetClientRect(window, &client) || client.right <= 0 ||
      client.bottom <= 0) {
    return false;
  }

  center.x = client.right / 2;
  center.y = client.bottom / 2;
  return ClientToScreen(window, &center) != FALSE;
}

/** Raise process/thread priority and request a 1 ms Windows timer resolution. */
void setRealtimePriority() {
  // Get current process handle
  HANDLE hProcess = GetCurrentProcess();
  HANDLE hThread = GetCurrentThread();

  // Set process to real-time priority class
  if (!SetPriorityClass(hProcess, REALTIME_PRIORITY_CLASS)) {
    // Fallback to HIGH if REALTIME fails (needs admin)
    SetPriorityClass(hProcess, HIGH_PRIORITY_CLASS);
  }

  // Set thread to time-critical
  SetThreadPriority(hThread, THREAD_PRIORITY_TIME_CRITICAL);

  // Prevent system sleep/CPU throttling
  SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_AWAYMODE_REQUIRED);

  // Set timer resolution to 1ms for better Sleep() precision
  timeBeginPeriod(1);
}

int main() {
  // Use physical screen coordinates for the pixel scanner.
  SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
  setRealtimePriority();
  // Root();

  // Temporarily log the focused window's center pixel while testing capture.
  PixelScanner scanner{};
  initializePixelScanner(scanner);
  while (true) {
    POINT crosshair{};
    PixelColor color{};
    if (getFocusedWindowCenter(crosshair) &&
        getPixel(scanner, crosshair.x, crosshair.y, color)) {
      std::cout << "Crosshair RGB: (" << static_cast<int>(color.r) << ", "
                << static_cast<int>(color.g) << ", "
                << static_cast<int>(color.b) << ")\n";
    } else {
      std::cout << "Couldn't read the focused window's center pixel.\n";
    }

    Sleep(100);
  }

  releasePixelScanner(scanner);
  return 0;
}
