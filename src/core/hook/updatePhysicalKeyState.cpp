#include "hook.h"

// Updates physical key state and returns whether the key was already down.
bool updatePhysicalKeyState(WORD vk, bool isKeyUp) {
  std::lock_guard<std::mutex> lk(gHotkeyMutex);
  bool wasDown = gPhysKeyState[vk];
  setPhysState(vk, !isKeyUp);
  return wasDown;
}
