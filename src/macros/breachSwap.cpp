#include "../core/core.h"
#include "macros.h"

/**
 * Attack, switch to the Breach mace for the hit, then switch back to the first item.
 * @param keys Macro key slots: initial item followed by Breach mace.
 */
void breachSwap(std::vector<std::string> keys) {
  std::string sword = keys[0];
  std::string mace = keys[1];

  leftClick();
  keyPress(mace);
  
  preciseSleep(50);  // 1 tick

  keyPress(sword);
}