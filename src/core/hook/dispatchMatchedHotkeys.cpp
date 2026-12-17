#include "hook.h"
#include <condition_variable>
#include <deque>
#include <thread>

std::mutex macroQueueMutex;
std::condition_variable macroQueueReady;
std::deque<int> macroQueue;

// Runs queued macros outside the low-level hook callback.
void runMacroQueue() {
  while (true) {
    int id;
    {
      std::unique_lock<std::mutex> lk(macroQueueMutex);
      macroQueueReady.wait(lk, [] { return !macroQueue.empty(); });
      id = macroQueue.front();
      macroQueue.pop_front();
    }

    handleHotkeys(id);
  }
}

// Adds a macro to the worker queue.
void queueMacro(int id) {
  {
    std::lock_guard<std::mutex> lk(macroQueueMutex);
    macroQueue.push_back(id);
  }
  macroQueueReady.notify_one();
}

// Runs every matched hotkey once, when Hold To Loop is disabled.
void dispatchMatchedHotkeys(const std::vector<size_t> &matches) {
  std::vector<int> ids;
  {
    std::lock_guard<std::mutex> lk(gHotkeyMutex);
    for (size_t i : matches) {
      if (i < gHotkeys.size())
        ids.push_back(gHotkeys[i].id);
    }
  }

  if (ids.empty())
    return;

  static std::once_flag macroThreadStarted;
  std::call_once(macroThreadStarted, [] {
    std::thread(runMacroQueue).detach();
  });

  for (int id : ids)
    queueMacro(id);
}
