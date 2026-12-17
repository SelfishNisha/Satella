#include "pixelScannerInternal.h"

/**
 * @param output Display output to attach Desktop Duplication to.
 * @return True when duplication was created successfully.
 */
bool createDuplication(PixelOutput& output) {
  // Release an outdated duplication object before making a new one.
  if (output.duplication) {
    output.duplication->Release();
    output.duplication = nullptr;
  }
  return output.device && output.output1 &&
         SUCCEEDED(output.output1->DuplicateOutput(output.device,
                                                    &output.duplication));
}
