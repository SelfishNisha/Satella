#include <atomic>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>
#include "../config/config.h"
#include "../core.h"

// global variables
struct HotkeyRuntime {
  std::atomic<bool> active{false};
};

inline std::atomic<bool> gPhysKeyState[256] = {};
inline HHOOK gHook = nullptr;
inline HHOOK gMouseHook = nullptr;
inline std::vector<std::unique_ptr<HotkeyRuntime>> gHotkeyRuntime;

void setPhysState(WORD vk, bool down);
void hotkeyRepeatLoop(size_t idx);
bool holdToLoopEnabled();
bool isAction(int nCode);
bool getPhysicalKeyState(WORD vk);
bool updatePhysicalKeyState(WORD vk, bool isKeyUp);
std::vector<size_t> findMatchingHotkeyIndices(WORD vk);
void dispatchMatchedHotkeys(const std::vector<size_t> &matches);
void startHoldLoops(const std::vector<size_t> &matches);
LRESULT CALLBACK LowLevelKeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK LowLevelMouseProc(int nCode, WPARAM wParam, LPARAM lParam);