#include "../core/core.h"
#include "macros.h"

/**
 * Use a respawn anchor, charge it with glowstone, then switch to the totem.
 * @param keys Macro key slots: anchor, glowstone, and totem.
 */
void singleAnchor(std::vector<std::string> keys) {
  std::string anchor = keys[0];
  std::string glowstone = keys[1];
  std::string totem = keys[2];

  keyPress(anchor);
  rightClick();

  preciseSleep(50); // 1 tick

  keyPress(glowstone);
  rightClick();

  preciseSleep(50); // 1 tick

  keyPress(totem);
  rightClick();
}