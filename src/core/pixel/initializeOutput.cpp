#include "pixelScannerInternal.h"

#include <new>

/**
 * @param output Output state to populate.
 * @param adapter Adapter that owns the display output.
 * @param source Display output to duplicate.
 * @param description Display bounds and attachment information.
 * @return True when the D3D device and duplication interface are ready.
 */
bool initializeOutput(PixelOutput& output, IDXGIAdapter* adapter,
                      IDXGIOutput* source,
                      const DXGI_OUTPUT_DESC& description) {
  output.desktopRect = description.DesktopCoordinates;
  output.width = output.desktopRect.right - output.desktopRect.left;
  output.height = output.desktopRect.bottom - output.desktopRect.top;
  if (output.width <= 0 || output.height <= 0) return false;

  // Retain the DXGI objects because the scanner reuses them between captures.
  adapter->AddRef();
  output.adapter = adapter;
  source->AddRef();
  output.output = source;
  if (FAILED(output.output->QueryInterface(
          __uuidof(IDXGIOutput1), reinterpret_cast<void**>(&output.output1)))) {
    return false;
  }

  // Create a D3D device for this adapter; retry without feature level 11.1
  // for older runtimes that reject that level in the first request.
  constexpr D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_1,
                                          D3D_FEATURE_LEVEL_11_0,
                                          D3D_FEATURE_LEVEL_10_1,
                                          D3D_FEATURE_LEVEL_10_0};
  D3D_FEATURE_LEVEL selected{};
  HRESULT result = D3D11CreateDevice(
      output.adapter, D3D_DRIVER_TYPE_UNKNOWN, nullptr,
      D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels,
      static_cast<UINT>(sizeof(levels) / sizeof(levels[0])),
      D3D11_SDK_VERSION, &output.device, &selected, &output.context);
  if (result == E_INVALIDARG) {
    result = D3D11CreateDevice(
        output.adapter, D3D_DRIVER_TYPE_UNKNOWN, nullptr,
        D3D11_CREATE_DEVICE_BGRA_SUPPORT, levels + 1,
        static_cast<UINT>(sizeof(levels) / sizeof(levels[0]) - 1),
        D3D11_SDK_VERSION, &output.device, &selected, &output.context);
  }
  if (FAILED(result) || !createDuplication(output)) return false;

  // Reserve storage for the latest frame from this display.
  try {
    output.cachedPixels.resize(static_cast<std::size_t>(output.width) *
                                output.height);
  } catch (const std::bad_alloc&) {
    return false;
  }
  return true;
}
