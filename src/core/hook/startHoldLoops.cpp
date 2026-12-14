#include "hook.h"

// Starts one repeat loop per matched hotkey unless a loop is already active.
void startHoldLoops(const std::vector<size_t> &matches) {
  for (size_t i : matches) {
    bool expected = false;
    {
      std::lock_guard<std::mutex> lk(gHotkeyMutex);
      if (i >= gHotkeyRuntime.size())
        continue;

      auto &rt = *gHotkeyRuntime[i];
      if (!rt.active.compare_exchange_strong(expected, true))
        continue;
    }

    std::thread(hotkeyRepeatLoop, i).detach();
  }
}
