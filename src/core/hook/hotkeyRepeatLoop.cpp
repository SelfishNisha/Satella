#include "hook.h"

// Repeatedly runs a hotkey while its physical key combination remains held.
void hotkeyRepeatLoop(size_t idx) {
  HotkeyBinding hk = {};
  HotkeyRuntime *rt = nullptr;
  {
    std::lock_guard<std::mutex> lk(gHotkeyMutex);
    if (idx >= gHotkeys.size() || idx >= gHotkeyRuntime.size())
      return;
    hk = gHotkeys[idx];
    rt = gHotkeyRuntime[idx].get();
  }

  do {
    handleHotkeys(hk.id);
  } while (holdToLoopEnabled() && gPhysKeyState[hk.keyVk] && (hk.modVk == 0 || gPhysKeyState[hk.modVk]));

  rt->active = false;
}