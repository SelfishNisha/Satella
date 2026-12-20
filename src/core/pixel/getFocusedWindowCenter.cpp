#include "pixelScanner.h"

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