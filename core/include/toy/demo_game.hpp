#pragma once
#include <cstddef>

#include "toy/device.hpp"
#include "toy/game.hpp"
#include "toy/jingle_player.hpp"

namespace toy {

/// Exercises every control: move, change speed, play a jingle, recenter and recolor.
class DemoGame : public Game {
 public:
  static constexpr int kSpriteSize = 16;
  static constexpr int kCenteredX = (kScreenWidth - kSpriteSize) / 2;
  static constexpr int kCenteredY = (kScreenHeight - kSpriteSize) / 2;
  static constexpr int kMinSpeed = 1;
  static constexpr int kMaxSpeed = 10;

  void update(const Input& input) override;
  void draw(Canvas& canvas) const override;
  int toneHz() const override { return jinglePlayer_.frequencyHz(); }

  int spriteX() const { return spriteX_; }
  int spriteY() const { return spriteY_; }
  int speed() const { return speed_; }

 private:
  void changeSpeed(int wheelClicks);
  void moveSprite(const Input& input);
  void centerSprite();
  void stepBackground(const Input& input);

  JinglePlayer jinglePlayer_;
  int spriteX_ = kCenteredX;
  int spriteY_ = kCenteredY;
  int speed_ = 3;
  std::size_t backgroundIndex_ = 0;
};

}  // namespace toy
