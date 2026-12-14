#include "hook.h"

// Checks whether a hook callback received a real keyboard action.
bool isAction(int nCode) {
  return nCode == HC_ACTION;
}