#include "desktop_controls.hpp"

void DesktopControls::pollEvents() {
  SDL_Event event;
  while (SDL_PollEvent(&event)) {
    handleEvent(event);
  }
}

void DesktopControls::handleEvent(const SDL_Event& event) {
  switch (event.type) {
    case SDL_QUIT:
      quitRequested_ = true;
      break;
    case SDL_KEYDOWN:
      handleKeyDown(event.key.keysym.sym);
      break;
    default:
      break;
  }
}

void DesktopControls::handleKeyDown(SDL_Keycode key) {
  if (key == SDLK_ESCAPE) {
    quitRequested_ = true;
  }
}
