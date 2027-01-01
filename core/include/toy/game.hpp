#pragma once
#include "toy/canvas.hpp"
#include "toy/input.hpp"

namespace toy {

class Game {
 public:
  virtual ~Game() = default;

  /// Advances the game by exactly one frame.
  virtual void update(const Input& input) = 0;
  virtual void draw(Canvas& canvas) const = 0;

  /// The tone the buzzer should sound now, or 0 for silence.
  virtual int toneHz() const = 0;
};

}  // namespace toy
