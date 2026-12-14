#pragma once

#include <Windows.h>
#include <atomic>
#include <mutex>
#include <set>
#include <string>
#include <variant>
#include <vector>

struct HotkeyBinding {
  WORD modVk;
  WORD keyVk;
  int id;
};

extern std::vector<HotkeyBinding> gHotkeys;

// Guards gHotkeys / gHook so the TUI thread and the hook thread don't touch them at the same time.
inline std::mutex gHotkeyMutex;

// Set by the TUI whenever config.json changes; consumed by the hook thread.
inline std::atomic<bool> gHotkeysDirty{false};

// Thread id of the thread running the hook message loop (set by installHotkeyHook).
inline DWORD gHookThreadId = 0;

void bindHotkey(int mk, WORD k, int id);
void handleHotkeys(int hkid);

void leftClick();
void rightClick();
void pressSideButton(std::variant<WORD, std::string> kc);
void keyPress(std::variant<WORD, std::string> kc);

WORD resolveKey(const std::string& key);
WORD resolveKey(WORD key);
WORD resolveKey(const std::variant<WORD, std::string>& key);

void registerHotkeys();

// Caller must hold g_hotkeyMutex.
void installHotkeyHook();
// Caller must hold g_hotkeyMutex.
void uninstallHotkeyHook();
// Rebinds g_hotkeys from config.json and reinstalls the hook. Must run on the hook thread (it owns the hook handle and message loop).
void rebindHotkeysOnHookThread();

void preciseSleep(double ms);