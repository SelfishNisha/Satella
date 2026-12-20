#include "macros.h"
#include "../core/pixel/pixelScanner.h"
#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

void triggerBot() {
  static std::once_flag threadStarted;

  std::call_once(threadStarted, [] {
    std::thread([] {
      try {
        PixelScanner scanner = getPixelScanner();
        if (!scanner.internal) return;

        for (;;) {
          POINT crosshair{};
          PixelColor color{};

          if (getFocusedWindowCenter(crosshair) &&
              getPixel(scanner, crosshair.x, crosshair.y, color)) {
            std::cout << "Crosshair RGB: ("
                      << static_cast<int>(color.r) << ", "
                      << static_cast<int>(color.g) << ", "
                      << static_cast<int>(color.b) << ")\n";
          }

          std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
      } catch (const std::exception& error) {
        std::cerr << "Trigger bot stopped: " << error.what() << '\n';
      } catch (...) {
        std::cerr << "Trigger bot stopped unexpectedly.\n";
      }
    }).detach();
  });
}