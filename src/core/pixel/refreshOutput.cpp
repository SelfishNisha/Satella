#include "pixelScannerInternal.h"

/**
 * @param output Display output whose latest desktop frame should be copied.
 * @return True when a current or cached frame is available.
 */
bool refreshOutput(PixelOutput& output) {
  // Recreate duplication if Windows invalidated it during a display change.
  if (!output.duplication && !createDuplication(output)) return output.hasFrame;

  // Wait briefly for the first frame; later captures can reuse the cached frame.
  DXGI_OUTDUPL_FRAME_INFO frameInfo{};
  IDXGIResource* resource = nullptr;
  HRESULT result = output.duplication->AcquireNextFrame(
      output.hasFrame ? 0 : 50, &frameInfo, &resource);
  if (result == DXGI_ERROR_WAIT_TIMEOUT) return output.hasFrame;
  if (result == DXGI_ERROR_ACCESS_LOST) {
    createDuplication(output);
    return output.hasFrame;
  }
  if (FAILED(result) || !resource) return output.hasFrame;

  // Create a CPU-readable staging texture when the output size changes.
  ID3D11Texture2D* frame = nullptr;
  result = resource->QueryInterface(__uuidof(ID3D11Texture2D),
                                    reinterpret_cast<void**>(&frame));
  if (SUCCEEDED(result) && frame) {
    D3D11_TEXTURE2D_DESC description{};
    frame->GetDesc(&description);
    if (!output.staging || description.Width != static_cast<UINT>(output.width) ||
        description.Height != static_cast<UINT>(output.height)) {
      if (output.staging) {
        output.staging->Release();
        output.staging = nullptr;
      }
      description.Usage = D3D11_USAGE_STAGING;
      description.BindFlags = 0;
      description.MiscFlags = 0;
      description.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
      result = output.device->CreateTexture2D(&description, nullptr,
                                               &output.staging);
    }

    if (SUCCEEDED(result) && output.staging) {
      output.context->CopyResource(output.staging, frame);
      D3D11_MAPPED_SUBRESOURCE mapped{};
      result = output.context->Map(output.staging, 0, D3D11_MAP_READ, 0,
                                   &mapped);
      if (SUCCEEDED(result)) {
        // DXGI stores bytes in BGRA order; expose them as RGB to callers.
        for (int y = 0; y < output.height; ++y) {
          const auto* row = static_cast<const std::uint8_t*>(mapped.pData) +
                            static_cast<std::size_t>(y) * mapped.RowPitch;
          for (int x = 0; x < output.width; ++x) {
            const std::size_t source = static_cast<std::size_t>(x) * 4;
            output.cachedPixels[static_cast<std::size_t>(y) * output.width + x] =
                PixelColor{row[source + 2], row[source + 1], row[source]};
          }
        }
        output.context->Unmap(output.staging, 0);
        output.hasFrame = true;
      }
    }
  }

  // Release the acquired frame before returning to Desktop Duplication.
  if (frame) frame->Release();
  resource->Release();
  output.duplication->ReleaseFrame();
  return output.hasFrame;
}
