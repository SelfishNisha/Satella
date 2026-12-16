#include "hook.h"

// Installs low-level keyboard and mouse hooks and creates repeat state for hotkeys.
// Caller must hold gHotkeyMutex.
void installHotkeyHook() {
  gHookThreadId = GetCurrentThreadId();

  gHotkeyRuntime.clear();
  gHotkeyRuntime.reserve(gHotkeys.size());
  for (size_t i = 0; i < gHotkeys.size(); ++i)
    gHotkeyRuntime.push_back(std::make_unique<HotkeyRuntime>());

  gHook = SetWindowsHookEx(WH_KEYBOARD_LL, LowLevelKeyboardProc, GetModuleHandle(NULL), 0);
  gMouseHook = SetWindowsHookEx(WH_MOUSE_LL, LowLevelMouseProc, GetModuleHandle(NULL), 0);
}