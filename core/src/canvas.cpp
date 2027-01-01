#include "toy/canvas.hpp"

#include <algorithm>
#include <cstddef>

namespace toy {

namespace {

bool isOnScreen(int x, int y) {
  return x >= 0 && x < kScreenWidth && y >= 0 && y < kScreenHeight;
}

std::size_t pixelIndex(int x, int y) {
  return static_cast<std::size_t>(y * kScreenWidth + x);
}

}  // namespace

void Canvas::clear(Color color) { pixels_.fill(color); }

void Canvas::fillRect(int x, int y, int width, int height, Color color) {
  const int left = std::max(x, 0);
  const int top = std::max(y, 0);
  const int right = std::min(x + width, kScreenWidth);
  const int bottom = std::min(y + height, kScreenHeight);

  for (int row = top; row < bottom; ++row) {
    for (int column = left; column < right; ++column) {
      setPixel(column, row, color);
    }
  }
}

void Canvas::drawSprite(const Sprite& sprite, int x, int y) {
  for (int row = 0; row < sprite.height; ++row) {
    for (int column = 0; column < sprite.width; ++column) {
      const Color color = sprite.pixels[row * sprite.width + column];
      if (color != sprite.transparent) {
        setPixel(x + column, y + row, color);
      }
    }
  }
}

Color Canvas::pixelAt(int x, int y) const {
  return isOnScreen(x, y) ? pixels_[pixelIndex(x, y)] : Color{0};
}

void Canvas::setPixel(int x, int y, Color color) {
  if (isOnScreen(x, y)) {
    pixels_[pixelIndex(x, y)] = color;
  }
}

}  // namespace toy
