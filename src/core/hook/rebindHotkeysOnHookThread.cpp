#include "hook.h"

// Reloads hotkey bindings from config and recreates the hook on the hook thread.
// The hook thread owns the hook handle and its message loop.
void rebindHotkeysOnHookThread() {
  std::lock_guard<std::mutex> lk(gHotkeyMutex);

  gHotkeys.clear();
  json config = getConfig();
  json macros = config["Macros"];
  for (json macro : macros) {
    if (macro["Enabled"].get<bool>()) {
      bindHotkey(resolveKey(macro["Mod Key"].get<std::string>()), resolveKey(macro["Key"].get<std::string>()), macro["ID"].get<int>());
    }
  }

  uninstallHotkeyHook();
  installHotkeyHook();
}