#include "hook.h"

// Receives mouse button events, updates physical state, and dispatches matches.
LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam) {
  if (nCode == HC_ACTION) {
    const MSLLHOOKSTRUCT *mouse = reinterpret_cast<const MSLLHOOKSTRUCT *>(lParam);
    if ((mouse->flags & LLMHF_INJECTED) == 0) {
      WORD vk = 0;
      bool isButtonUp = false;

      switch (wParam) {
        case WM_LBUTTONDOWN: vk = VK_LBUTTON; break;
        case WM_LBUTTONUP: vk = VK_LBUTTON; isButtonUp = true; break;
        case WM_RBUTTONDOWN: vk = VK_RBUTTON; break;
        case WM_RBUTTONUP: vk = VK_RBUTTON; isButtonUp = true; break;
        case WM_MBUTTONDOWN: vk = VK_MBUTTON; break;
        case WM_MBUTTONUP: vk = VK_MBUTTON; isButtonUp = true; break;
        case WM_XBUTTONDOWN:
        case WM_XBUTTONUP:
          vk = (HIWORD(mouse->mouseData) == XBUTTON1) ? VK_XBUTTON1 : VK_XBUTTON2;
          isButtonUp = (wParam == WM_XBUTTONUP);
          break;
        default: break;
      }

      if (vk != 0) {
        bool wasDown = updatePhysicalKeyState(vk, isButtonUp);

        // Fire only on the down transition, ignoring repeated down notifications.
        if (!isButtonUp && !wasDown) {
          std::vector<size_t> matches = findMatchingHotkeyIndices(vk);
          if (holdToLoopEnabled()) {
            startHoldLoops(matches);
          } else {
            dispatchMatchedHotkeys(matches);
          }
        }
      }
    }
  }

  return CallNextHookEx(NULL, nCode, wParam, lParam);
}