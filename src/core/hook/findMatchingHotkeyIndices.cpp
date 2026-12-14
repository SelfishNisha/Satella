#include "hook.h"

// Finds hotkey bindings whose modifier and key match the current event.
std::vector<size_t> findMatchingHotkeyIndices(WORD vk) {
  std::lock_guard<std::mutex> lk(gHotkeyMutex);
  std::vector<size_t> matches;

  for (size_t i = 0; i < gHotkeys.size(); ++i) {
    const auto &hk = gHotkeys[i];
    bool modOk = (hk.modVk == 0) || gPhysKeyState[hk.modVk];
    if (modOk && hk.keyVk == vk)
      matches.push_back(i);
  }

  return matches;
}
