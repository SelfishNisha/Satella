#include "pixelScannerInternal.h"

/**
 * @param output Display output whose DXGI and D3D resources should be released.
 */
void releasePixelOutput(PixelOutput& output) {
  // Release interfaces in reverse order of how they are used.
  if (output.staging) output.staging->Release();
  if (output.duplication) output.duplication->Release();
  if (output.output1) output.output1->Release();
  if (output.output) output.output->Release();
  if (output.context) output.context->Release();
  if (output.device) output.device->Release();
  if (output.adapter) output.adapter->Release();

  // Clear the pointers so repeated cleanup is safe.
  output.staging = nullptr;
  output.duplication = nullptr;
  output.output1 = nullptr;
  output.output = nullptr;
  output.context = nullptr;
  output.device = nullptr;
  output.adapter = nullptr;
}
