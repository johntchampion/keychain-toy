#include "toy/demo_game.hpp"

#include <algorithm>

#include "demo_sprite.hpp"

namespace toy {

namespace {

constexpr Note kJingle[] = {{523, 4}, {659, 4}, {784, 4}, {0, 2}, {1047, 8}};

constexpr Color kBackgrounds[] = {
    rgb(30, 40, 80), rgb(20, 90, 70), rgb(110, 40, 60), rgb(80, 60, 120), rgb(40, 40, 40),
};
constexpr std::size_t kBackgroundCount = sizeof(kBackgrounds) / sizeof(kBackgrounds[0]);

int heldDirection(const Input& input, Button negative, Button positive) {
  return static_cast<int>(input.isHeld(positive)) - static_cast<int>(input.isHeld(negative));
}

}  // namespace

void DemoGame::update(const Input& input) {
  jinglePlayer_.advanceFrame();
  if (input.wasPressed(Button::A)) {
    jinglePlayer_.play(kJingle);
  }

  changeSpeed(input.wheelClicks());
  moveSprite(input);
  if (input.wasPressed(Button::B)) {
    centerSprite();
  }
  stepBackground(input);
}

void DemoGame::draw(Canvas& canvas) const {
  canvas.clear(kBackgrounds[backgroundIndex_]);
  canvas.drawSprite(kDemoSprite, spriteX_, spriteY_);
}

void DemoGame::changeSpeed(int wheelClicks) {
  speed_ = std::clamp(speed_ + wheelClicks, kMinSpeed, kMaxSpeed);
}

void DemoGame::moveSprite(const Input& input) {
  const int stepX = speed_ * heldDirection(input, Button::Left, Button::Right);
  const int stepY = speed_ * heldDirection(input, Button::Up, Button::Down);
  spriteX_ = std::clamp(spriteX_ + stepX, 0, kScreenWidth - kSpriteSize);
  spriteY_ = std::clamp(spriteY_ + stepY, 0, kScreenHeight - kSpriteSize);
}

void DemoGame::centerSprite() {
  spriteX_ = kCenteredX;
  spriteY_ = kCenteredY;
}

void DemoGame::stepBackground(const Input& input) {
  if (input.wasPressed(Button::RightShoulder)) {
    backgroundIndex_ = (backgroundIndex_ + 1) % kBackgroundCount;
  }
  if (input.wasPressed(Button::LeftShoulder)) {
    backgroundIndex_ = (backgroundIndex_ + kBackgroundCount - 1) % kBackgroundCount;
  }
}

}  // namespace toy
