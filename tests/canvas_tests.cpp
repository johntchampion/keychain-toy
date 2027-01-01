#include "canvas_tests.hpp"

#include "expect.hpp"
#include "toy/canvas.hpp"

namespace {

using toy::kScreenHeight;
using toy::kScreenWidth;

constexpr toy::Color kBackground = toy::rgb(0, 0, 255);
constexpr toy::Color kInk = toy::rgb(255, 0, 0);
constexpr toy::Color kTransparent = toy::rgb(255, 0, 255);

constexpr int kSolidSize = 4;
constexpr toy::Color kSolidPixels[kSolidSize * kSolidSize] = {
    kInk, kInk, kInk, kInk, kInk, kInk, kInk, kInk,
    kInk, kInk, kInk, kInk, kInk, kInk, kInk, kInk,
};
constexpr toy::Sprite kSolidSprite{kSolidSize, kSolidSize, kSolidPixels, kTransparent};

toy::Canvas canvas;

int countInkPixels() {
  int count = 0;
  for (int y = 0; y < kScreenHeight; ++y) {
    for (int x = 0; x < kScreenWidth; ++x) {
      count += canvas.pixelAt(x, y) == kInk ? 1 : 0;
    }
  }
  return count;
}

/// True if the ink fills exactly this on-screen rectangle and nothing else.
bool inkCoversOnly(int left, int top, int width, int height) {
  for (int y = top; y < top + height; ++y) {
    for (int x = left; x < left + width; ++x) {
      if (canvas.pixelAt(x, y) != kInk) {
        return false;
      }
    }
  }
  return countInkPixels() == width * height;
}

void fillRectOnCleanCanvas(int x, int y, int width, int height) {
  canvas.clear(kBackground);
  canvas.fillRect(x, y, width, height, kInk);
}

void drawSolidSpriteOnCleanCanvas(int x, int y) {
  canvas.clear(kBackground);
  canvas.drawSprite(kSolidSprite, x, y);
}

void testRgbPacksChannels() {
  expect(toy::rgb(255, 0, 0) == 0xF800, "rgb puts red in the top 5 bits");
  expect(toy::rgb(0, 255, 0) == 0x07E0, "rgb puts green in the middle 6 bits");
  expect(toy::rgb(0, 0, 255) == 0x001F, "rgb puts blue in the bottom 5 bits");
}

void testClearFillsScreen() {
  canvas.clear(kInk);
  expect(inkCoversOnly(0, 0, kScreenWidth, kScreenHeight), "clear fills the whole screen");
}

void testFillRectClipsAtEveryEdge() {
  fillRectOnCleanCanvas(10, 20, 5, 6);
  expect(inkCoversOnly(10, 20, 5, 6), "fillRect fills exactly its rectangle");
  fillRectOnCleanCanvas(-2, 50, 5, 5);
  expect(inkCoversOnly(0, 50, 3, 5), "fillRect clips at the left edge");
  fillRectOnCleanCanvas(kScreenWidth - 3, 50, 5, 5);
  expect(inkCoversOnly(kScreenWidth - 3, 50, 3, 5), "fillRect clips at the right edge");
  fillRectOnCleanCanvas(50, -2, 5, 5);
  expect(inkCoversOnly(50, 0, 5, 3), "fillRect clips at the top edge");
  fillRectOnCleanCanvas(50, kScreenHeight - 3, 5, 5);
  expect(inkCoversOnly(50, kScreenHeight - 3, 5, 3), "fillRect clips at the bottom edge");
  fillRectOnCleanCanvas(kScreenWidth, kScreenHeight, 5, 5);
  expect(countInkPixels() == 0, "fillRect draws nothing when fully off screen");
}

void testSpriteClipsAtEveryEdge() {
  drawSolidSpriteOnCleanCanvas(10, 20);
  expect(inkCoversOnly(10, 20, 4, 4), "sprite covers exactly its own area");
  drawSolidSpriteOnCleanCanvas(-1, 50);
  expect(inkCoversOnly(0, 50, 3, 4), "sprite clips at the left edge");
  drawSolidSpriteOnCleanCanvas(kScreenWidth - 3, 50);
  expect(inkCoversOnly(kScreenWidth - 3, 50, 3, 4), "sprite clips at the right edge");
  drawSolidSpriteOnCleanCanvas(50, -1);
  expect(inkCoversOnly(50, 0, 4, 3), "sprite clips at the top edge");
  drawSolidSpriteOnCleanCanvas(50, kScreenHeight - 3);
  expect(inkCoversOnly(50, kScreenHeight - 3, 4, 3), "sprite clips at the bottom edge");
  drawSolidSpriteOnCleanCanvas(-kSolidSize, -kSolidSize);
  expect(countInkPixels() == 0, "sprite draws nothing when fully off screen");
}

void testSpriteSkipsTransparentPixels() {
  static constexpr toy::Color kCheckeredPixels[] = {kInk, kTransparent, kTransparent, kInk};
  static constexpr toy::Sprite kCheckeredSprite{2, 2, kCheckeredPixels, kTransparent};

  canvas.clear(kBackground);
  canvas.drawSprite(kCheckeredSprite, 30, 40);

  expect(canvas.pixelAt(30, 40) == kInk && canvas.pixelAt(31, 41) == kInk,
         "sprite draws its opaque pixels");
  expect(canvas.pixelAt(31, 40) == kBackground && canvas.pixelAt(30, 41) == kBackground,
         "sprite leaves the background behind transparent pixels");
}

}  // namespace

void runCanvasTests() {
  testRgbPacksChannels();
  testClearFillsScreen();
  testFillRectClipsAtEveryEdge();
  testSpriteClipsAtEveryEdge();
  testSpriteSkipsTransparentPixels();
}
