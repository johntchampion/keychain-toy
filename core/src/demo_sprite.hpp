#pragma once
#include <array>
#include <cstddef>

#include "toy/canvas.hpp"
#include "toy/demo_game.hpp"

namespace toy {

constexpr std::size_t kDemoSpritePixelCount = DemoGame::kSpriteSize * DemoGame::kSpriteSize;
constexpr Color kDemoSpriteTransparent = rgb(255, 0, 255);

constexpr char kDemoSpriteArt[kDemoSpritePixelCount + 1] =
    "     ######     "
    "   ##oooooo##   "
    "  #oooooooooo#  "
    " #oooooooooooo# "
    " #oooooooooooo# "
    "#ooo##oooo##ooo#"
    "#ooo##oooo##ooo#"
    "#oooooooooooooo#"
    "#oooooooooooooo#"
    "#oo#oooooooo#oo#"
    "#ooo#oooooo#ooo#"
    " #ooo######ooo# "
    " #oooooooooooo# "
    "  #oooooooooo#  "
    "   ##oooooo##   "
    "     ######     ";

constexpr Color demoSpriteColor(char symbol) {
  switch (symbol) {
    case '#': return rgb(60, 30, 20);
    case 'o': return rgb(255, 205, 60);
    default: return kDemoSpriteTransparent;
  }
}

constexpr std::array<Color, kDemoSpritePixelCount> paintDemoSprite() {
  std::array<Color, kDemoSpritePixelCount> pixels{};
  for (std::size_t i = 0; i < pixels.size(); ++i) {
    pixels[i] = demoSpriteColor(kDemoSpriteArt[i]);
  }
  return pixels;
}

constexpr auto kDemoSpritePixels = paintDemoSprite();
constexpr Sprite kDemoSprite{DemoGame::kSpriteSize, DemoGame::kSpriteSize,
                             kDemoSpritePixels.data(), kDemoSpriteTransparent};

}  // namespace toy
