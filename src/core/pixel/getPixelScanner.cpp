#include "pixelScanner.h"

// So we can use the pixel scanner everywhere.
PixelScanner getPixelScanner() {
  PixelScanner scanner{};
  initializePixelScanner(scanner);

  return scanner;
}