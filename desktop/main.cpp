#include <SDL.h>

#include <cstdio>
#include <exception>

#include "desktop_controls.hpp"
#include "desktop_window.hpp"
#include "frame_pacer.hpp"
#include "sdl_session.hpp"
#include "toy/canvas.hpp"

namespace {

toy::Canvas canvas;

void drawPlaceholder() {
  canvas.clear(toy::rgb(30, 40, 80));
  canvas.fillRect(132, 112, 16, 16, toy::rgb(255, 200, 60));
}

void runUntilQuit() {
  SdlSession session(SDL_INIT_VIDEO);
  DesktopWindow window;
  DesktopControls controls;
  FramePacer pacer;

  while (!controls.quitRequested()) {
    controls.pollEvents();
    drawPlaceholder();
    window.show(canvas);
    pacer.waitForNextFrame();
  }
}

}  // namespace

int main(int, char**) {
  try {
    runUntilQuit();
  } catch (const std::exception& error) {
    std::fprintf(stderr, "keychain_toy: %s\n", error.what());
    return 1;
  }
  return 0;
}
