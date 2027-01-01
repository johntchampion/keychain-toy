#include <SDL.h>

#include <cstdio>
#include <exception>

#include "desktop_controls.hpp"
#include "desktop_window.hpp"
#include "frame_pacer.hpp"
#include "sdl_session.hpp"

namespace {

void runUntilQuit() {
  SdlSession session(SDL_INIT_VIDEO);
  DesktopWindow window;
  DesktopControls controls;
  FramePacer pacer;

  while (!controls.quitRequested()) {
    controls.pollEvents();
    window.showBlank();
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
