#include "hook.h"

// so binding "Shift" matches either physical shift key etc
void setPhysState(WORD vk, bool down) {
  gPhysKeyState[vk] = down;
  switch (vk) {
    case VK_LSHIFT:
    case VK_RSHIFT:
      gPhysKeyState[VK_SHIFT] = down;
      break;
    case VK_LCONTROL:
    case VK_RCONTROL:
      gPhysKeyState[VK_CONTROL] = down;
      break;
    case VK_LMENU:
    case VK_RMENU:
      gPhysKeyState[VK_MENU] = down;
      break;
  }
}