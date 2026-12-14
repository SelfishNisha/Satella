#include "../ui.h"
#include "core.h"

// marks hotkeys dirty and posts a rebuild message to the hook thread
void requestHotkeyRebuild() {
  gHotkeysDirty = true;
  if (gHookThreadId != 0) {
    PostThreadMessage(gHookThreadId, WM_APP + 1, 0, 0);
  }
}
