#pragma once
#include <SDL.h>

/// Turns keyboard and mouse events into the toy's controls.
class DesktopControls {
 public:
  void pollEvents();

  bool quitRequested() const { return quitRequested_; }

 private:
  void handleEvent(const SDL_Event& event);
  void handleKeyDown(SDL_Keycode key);

  bool quitRequested_ = false;
};
