#pragma once
#include <array>
#include <cstddef>

namespace toy {

enum class Button { Up, Down, Left, Right, A, B, LeftShoulder, RightShoulder, Count };

constexpr std::size_t kButtonCount = static_cast<std::size_t>(Button::Count);
using ButtonStates = std::array<bool, kButtonCount>;

/// Everything the player did during one frame.
class Input {
 public:
  /// Call once per frame. Positive wheelClicks means scrolled up.
  void beginFrame(const ButtonStates& heldNow, int wheelClicks);

  bool isHeld(Button button) const;
  bool wasPressed(Button button) const;
  int wheelClicks() const { return wheelClicks_; }

 private:
  ButtonStates held_{};
  ButtonStates heldLastFrame_{};
  int wheelClicks_ = 0;
};

}  // namespace toy
