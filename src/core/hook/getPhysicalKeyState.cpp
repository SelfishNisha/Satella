#include "hook.h"

// Gets the latest physical state for a key without exposing the shared state.
bool getPhysicalKeyState(WORD vk) {
  std::lock_guard<std::mutex> lk(gHotkeyMutex);
  return gPhysKeyState[vk];
}
