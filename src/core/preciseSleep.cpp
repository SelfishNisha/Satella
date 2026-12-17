#include "core.h"

/**
 * @param ms Delay duration in milliseconds.
 */
void preciseSleep(double ms) {
  // Convert the performance-counter frequency to ticks per millisecond.
  double frequency = [] {
    LARGE_INTEGER f;
    QueryPerformanceFrequency(&f);
    return static_cast<double>(f.QuadPart) / 1000.0;
  }();

  LARGE_INTEGER start;
  QueryPerformanceCounter(&start);

  // Keep yielding until the requested high-resolution delay has elapsed.
  while (true) {
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    double elapsed =
        static_cast<double>(now.QuadPart - start.QuadPart) / frequency;
    if (elapsed >= ms) break;
    Sleep(0);  // yield, don't peg the CPU
  }
}