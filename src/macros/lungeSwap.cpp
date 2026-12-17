#include "../core/core.h"
#include "macros.h"

/**
 * Attack, switch briefly to the lunge spear, then switch back to the first item.
 * @param keys Macro key slots: zero-cooldown item followed by lunge spear.
 */
void lungeSwap(std::vector<std::string> keys) {
  std::string zcd = keys[0]; // zero cooldown
  std::string spear = keys[1];

  leftClick();
  keyPress(spear);

  preciseSleep(50);  // 1 tick

  keyPress(zcd);
}