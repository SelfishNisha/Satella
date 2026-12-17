#include "pixelScannerInternal.h"

#include <new>
#include <utility>

/**
 * @param scanner Scanner state that will own the initialized display outputs.
 * @return True when at least one desktop output is ready for duplication.
 */
bool initializePixelOutputs(PixelScannerInternal& scanner) {
  if (scanner.outputsInitialized) return !scanner.outputs.empty();
  scanner.outputsInitialized = true;

  // Create a DXGI factory, then enumerate each graphics adapter and its displays.
  IDXGIFactory1* factory = nullptr;
  if (FAILED(CreateDXGIFactory1(__uuidof(IDXGIFactory1),
                                reinterpret_cast<void**>(&factory)))) {
    return false;
  }

  for (UINT adapterIndex = 0;; ++adapterIndex) {
    IDXGIAdapter1* adapter = nullptr;
    if (factory->EnumAdapters1(adapterIndex, &adapter) == DXGI_ERROR_NOT_FOUND)
      break;
    if (!adapter) continue;

    for (UINT outputIndex = 0;; ++outputIndex) {
      IDXGIOutput* output = nullptr;
      if (adapter->EnumOutputs(outputIndex, &output) == DXGI_ERROR_NOT_FOUND)
        break;
      if (!output) continue;

      // Only duplicate attached desktop displays.
      DXGI_OUTPUT_DESC description{};
      if (SUCCEEDED(output->GetDesc(&description)) &&
          description.AttachedToDesktop) {
        std::unique_ptr<PixelOutput> capture(new (std::nothrow) PixelOutput());
        if (capture && initializeOutput(*capture, adapter, output, description)) {
          scanner.outputs.push_back(std::move(capture));
        } else if (capture) {
          releasePixelOutput(*capture);
        }
      }
      output->Release();
    }
    adapter->Release();
  }

  factory->Release();
  return !scanner.outputs.empty();
}
