#pragma once
#include <array>
#include <cstdint>

#include "toy/device.hpp"

namespace toy {

using Color = std::uint16_t;

/// Packs 8-bit channels into RGB565, the display's native format.
constexpr Color rgb(int red, int green, int blue) {
  return static_cast<Color>(((red & 0xF8) << 8) | ((green & 0xFC) << 3) | (blue >> 3));
}

struct Sprite {
  int width;
  int height;
  const Color* pixels;
  Color transparent;
};

/// One full frame. Uses 134,400 bytes, so never put it on the stack.
class Canvas {
 public:
  void clear(Color color);
  void fillRect(int x, int y, int width, int height, Color color);
  void drawSprite(const Sprite& sprite, int x, int y);

  Color pixelAt(int x, int y) const;
  const Color* pixels() const { return pixels_.data(); }

 private:
  void setPixel(int x, int y, Color color);

  std::array<Color, kScreenWidth * kScreenHeight> pixels_{};
};

}  // namespace toy
