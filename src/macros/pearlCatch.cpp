#include "macros.h"
#include "../core/core.h"

enum Speed {
  Slow = 200, // 4 tick
  Medium = 100, // 2 tick
  Fast = 50 // 1 tick
};

/**
 * @param speed Configured speed label.
 * @return Its timing value, defaulting to Medium for unknown labels.
 */
Speed getSpeed(std::string& speed) {
  if (speed == "Slow")
    return Speed::Slow;

  if (speed == "Medium")
    return Speed::Medium;

  if (speed == "Fast")
    return Speed::Fast;

  return Speed::Medium;
}

/**
 * @param speed Timing preset to convert.
 * @return Delay in milliseconds represented by the preset.
 */
int getMs(Speed speed) {
  return static_cast<int>(speed);
}

/**
 * Throw a pearl, wait for the configured timing, then use a wind charge.
 * @param keys Macro key slots: pearl key followed by wind-charge key.
 * @param extra Macro extras; the first value selects the timing preset.
 */
void pearlCatch(std::vector<std::string> keys, std::vector<ExtraValue> extra) {
  std::string pearl = keys[0];
  std::string windCharge = keys[1];

  std::string speedString = std::get<std::string>(extra[0]);
  Speed speed = getSpeed(speedString);

  keyPress(pearl);
  rightClick();

  preciseSleep(getMs(speed));

  keyPress(windCharge);
  rightClick();
}