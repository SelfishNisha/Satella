#include "../core/core.h"
#include "macros.h"

/**
 * Attack with the axe, switch to the mace, and optionally switch back afterward.
 * @param keys Macro key slots: axe followed by mace.
 * @param extra Macro extras; the first value is the optional switch-back key.
 */
void stunSlam(std::vector<std::string> keys, std::vector<ExtraValue> extra) {
  std::string axe = keys[0];
  std::string mace = keys[1];

  std::string switchBackTo = std::get<std::string>(extra[0]);

  keyPress(axe);
  leftClick();
  preciseSleep(45);  // 0.85 tick
  keyPress(mace);
  leftClick();
  
  if (switchBackTo.compare("")) {
    preciseSleep(100); // 2 tick
    keyPress(switchBackTo);
  }
}