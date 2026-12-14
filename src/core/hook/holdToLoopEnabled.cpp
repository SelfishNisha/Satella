#include "hook.h"

// Checks whether keyboard hotkeys should repeat while held down.
bool holdToLoopEnabled() {
  json config = getConfig();
  return config.contains("Hold To Loop") && config["Hold To Loop"].get<bool>();
}