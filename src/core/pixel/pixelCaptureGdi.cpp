#include "pixelScannerInternal.h"

#include <cstdint>
#include <new>

/**
 * @param rect Physical desktop region to capture.
 * @param image Receives the RGB pixels from the region.
 * @return True when GDI successfully captures and copies the region.
 */
bool captureGdi(const RECT& rect, PixelImage& image) {
  // Calculate the bitmap size and get a device context for the desktop.
  const int width = rect.right - rect.left;
  const int height = rect.bottom - rect.top;
  HDC screen = GetDC(nullptr);
  if (!screen) return false;

  HDC memory = CreateCompatibleDC(screen);
  if (!memory) {
    ReleaseDC(nullptr, screen);
    return false;
  }

  // Create a top-down 32-bit bitmap so rows match screen coordinate order.
  BITMAPINFO bitmapInfo{};
  bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bitmapInfo.bmiHeader.biWidth = width;
  bitmapInfo.bmiHeader.biHeight = -height;
  bitmapInfo.bmiHeader.biPlanes = 1;
  bitmapInfo.bmiHeader.biBitCount = 32;
  bitmapInfo.bmiHeader.biCompression = BI_RGB;

  // Copy the desktop region into the bitmap and convert BGRA bytes to RGB.
  void* bits = nullptr;
  HBITMAP bitmap = CreateDIBSection(screen, &bitmapInfo, DIB_RGB_COLORS, &bits,
                                    nullptr, 0);
  HGDIOBJ previous = bitmap ? SelectObject(memory, bitmap) : nullptr;
  const bool copied = bitmap && bits &&
                      BitBlt(memory, 0, 0, width, height, screen, rect.left,
                             rect.top, SRCCOPY | CAPTUREBLT);

  bool success = false;
  if (copied) {
    try {
      image.x = rect.left;
      image.y = rect.top;
      image.width = width;
      image.height = height;
      image.pixels.resize(static_cast<std::size_t>(width) * height);
      const auto* source = static_cast<const std::uint8_t*>(bits);
      for (std::size_t i = 0; i < image.pixels.size(); ++i) {
        image.pixels[i] = PixelColor{source[i * 4 + 2], source[i * 4 + 1],
                                     source[i * 4]};
      }
      success = true;
    } catch (const std::bad_alloc&) {
      image = PixelImage{};
    }
  }

  // Restore and release the GDI objects acquired for this capture.
  if (previous && previous != HGDI_ERROR) SelectObject(memory, previous);
  if (bitmap) DeleteObject(bitmap);
  DeleteDC(memory);
  ReleaseDC(nullptr, screen);
  return success;
}
