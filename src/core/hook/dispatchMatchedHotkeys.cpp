#include "hook.h"

// Runs every matched hotkey once, when Hold To Loop is disabled.
void dispatchMatchedHotkeys(const std::vector<size_t> &matches) {
  for (size_t i : matches) {
    std::lock_guard<std::mutex> lk(gHotkeyMutex);
    if (i >= gHotkeys.size())
      continue;
    handleHotkeys(gHotkeys[i].id);
  }
}
