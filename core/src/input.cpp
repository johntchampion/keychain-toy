#include "toy/input.hpp"

namespace toy {

void Input::beginFrame(const ButtonStates& heldNow, int wheelClicks) {
  heldLastFrame_ = held_;
  held_ = heldNow;
  wheelClicks_ = wheelClicks;
}

bool Input::isHeld(Button button) const { return held_[static_cast<std::size_t>(button)]; }

bool Input::wasPressed(Button button) const {
  return isHeld(button) && !heldLastFrame_[static_cast<std::size_t>(button)];
}

}  // namespace toy
