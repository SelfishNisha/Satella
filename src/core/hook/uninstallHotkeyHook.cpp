#include "hook.h"

// Removes the low-level keyboard hook if it is currently installed.
// Caller must hold gHotkeyMutex.
void uninstallHotkeyHook() {
  if (gHook) {
    UnhookWindowsHookEx(gHook);
    gHook = nullptr;
  }
  if (gMouseHook) {
    UnhookWindowsHookEx(gMouseHook);
    gMouseHook = nullptr;
  }
}