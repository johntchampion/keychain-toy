#include "desktop_controls.hpp"

#include <cstddef>
#include <optional>

namespace {

std::optional<toy::Button> buttonForKey(SDL_Keycode key) {
  switch (key) {
    case SDLK_UP: return toy::Button::Up;
    case SDLK_DOWN: return toy::Button::Down;
    case SDLK_LEFT: return toy::Button::Left;
    case SDLK_RIGHT: return toy::Button::Right;
    case SDLK_x: return toy::Button::A;
    case SDLK_z: return toy::Button::B;
    case SDLK_a: return toy::Button::LeftShoulder;
    case SDLK_s: return toy::Button::RightShoulder;
    default: return std::nullopt;
  }
}

}  // namespace

void DesktopControls::readFrame(toy::Input& input) {
  pressedThisFrame_ = {};
  wheelClicks_ = 0;

  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    handleEvent(event);
  }

  input.beginFrame(heldAtAnyPointThisFrame(), wheelClicks_);
}

void DesktopControls::handleEvent(const SDL_Event& event) {
  switch (event.type) {
    case SDL_QUIT:
      quitRequested_ = true;
      break;
    case SDL_KEYDOWN:
      if (!event.key.repeat) {
        handleKeyDown(event.key.keysym.sym);
      }
      break;
    case SDL_KEYUP:
      handleKeyUp(event.key.keysym.sym);
      break;
    case SDL_MOUSEWHEEL:
      handleWheel(event.wheel);
      break;
    default:
      break;
  }
}

void DesktopControls::handleKeyDown(SDL_Keycode key) {
  if (key == SDLK_ESCAPE) {
    quitRequested_ = true;
  } else if (key == SDLK_RIGHTBRACKET) {
    ++wheelClicks_;
  } else if (key == SDLK_LEFTBRACKET) {
    --wheelClicks_;
  } else if (const auto button = buttonForKey(key)) {
    held_[static_cast<std::size_t>(*button)] = true;
    pressedThisFrame_[static_cast<std::size_t>(*button)] = true;
  }
}

void DesktopControls::handleKeyUp(SDL_Keycode key) {
  if (const auto button = buttonForKey(key)) {
    held_[static_cast<std::size_t>(*button)] = false;
  }
}

void DesktopControls::handleWheel(const SDL_MouseWheelEvent& wheel) {
  // "Natural" scrolling reverses the sign, but the toy needs the wheel's physical direction.
  const bool isReversed = wheel.direction == SDL_MOUSEWHEEL_FLIPPED;
  wheelClicks_ += isReversed ? -wheel.y : wheel.y;
}

toy::ButtonStates DesktopControls::heldAtAnyPointThisFrame() const {
  toy::ButtonStates states = held_;
  for (std::size_t i = 0; i < states.size(); ++i) {
    states[i] = states[i] || pressedThisFrame_[i];
  }
  return states;
}
