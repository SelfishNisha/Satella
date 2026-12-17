#pragma once

#include "pixelScanner.h"

#include <d3d11.h>
#include <dxgi1_2.h>
#include <memory>

struct PixelOutput {
  // Desktop bounds and cached frame for this display output.
  RECT desktopRect{};
  IDXGIAdapter* adapter = nullptr;
  IDXGIOutput* output = nullptr;
  IDXGIOutput1* output1 = nullptr;
  ID3D11Device* device = nullptr;
  ID3D11DeviceContext* context = nullptr;
  IDXGIOutputDuplication* duplication = nullptr;
  ID3D11Texture2D* staging = nullptr;
  int width = 0;
  int height = 0;
  std::vector<PixelColor> cachedPixels;
  bool hasFrame = false;
};

struct PixelScannerInternal {
  // DXGI output resources are initialized lazily by initializePixelOutputs.
  std::vector<std::unique_ptr<PixelOutput>> outputs;
  bool outputsInitialized = false;
};

bool initializePixelOutputs(PixelScannerInternal& scanner);
bool initializeOutput(PixelOutput& output, IDXGIAdapter* adapter,
                      IDXGIOutput* source,
                      const DXGI_OUTPUT_DESC& description);
bool createDuplication(PixelOutput& output);
bool refreshOutput(PixelOutput& output);
void releasePixelOutput(PixelOutput& output);
RECT intersectRects(const RECT& a, const RECT& b);
bool captureDxgi(PixelScannerInternal& scanner, const RECT& screenRect,
                 PixelImage& image);
bool captureGdi(const RECT& screenRect, PixelImage& image);
void setPhysicalDpiAwareness();
bool colorMatches(PixelColor actual, PixelColor target, int tolerance);
