#pragma once
#include <SDL.h>

#include "toy/input.hpp"

/// Turns keyboard and mouse events into the toy's controls.
class DesktopControls {
 public:
  /// Gathers everything that happened since the last call into one frame of input.
  void readFrame(toy::Input& input);

  bool quitRequested() const { return quitRequested_; }

 private:
  void handleEvent(const SDL_Event& event);
  void handleKeyDown(SDL_Keycode key);
  void handleKeyUp(SDL_Keycode key);
  void handleWheel(const SDL_MouseWheelEvent& wheel);
  toy::ButtonStates heldAtAnyPointThisFrame() const;

  toy::ButtonStates held_{};
  toy::ButtonStates pressedThisFrame_{};
  int wheelClicks_ = 0;
  bool quitRequested_ = false;
};
