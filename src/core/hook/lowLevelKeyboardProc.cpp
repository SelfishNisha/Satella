#include "hook.h"

// Receives keyboard events, updates physical key state, and dispatches matches.
LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam) {
  if (nCode == HC_ACTION) {
    KBDLLHOOKSTRUCT *kb = (KBDLLHOOKSTRUCT *)lParam;
    bool isInjected = (kb->flags & LLKHF_INJECTED) != 0;
    bool isKeyUp = (kb->flags & LLKHF_UP) != 0;
    WORD vk = (WORD)kb->vkCode;

    if (!isInjected) {
      bool wasDown = updatePhysicalKeyState(vk, isKeyUp);

      // Fire only on the down transition, ignoring key-repeat.
      if (!isKeyUp && !wasDown) {
        std::vector<size_t> matches = findMatchingHotkeyIndices(vk);

        if (holdToLoopEnabled()) {
          startHoldLoops(matches);
        } else {
          dispatchMatchedHotkeys(matches);
        }
      }
    }
  }

  return CallNextHookEx(NULL, nCode, wParam, lParam);
}