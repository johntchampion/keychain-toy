#include <SDL.h>

#include <cstdio>
#include <exception>

#include "desktop_buzzer.hpp"
#include "desktop_controls.hpp"
#include "desktop_window.hpp"
#include "frame_pacer.hpp"
#include "sdl_session.hpp"
#include "toy/canvas.hpp"
#include "toy/demo_game.hpp"
#include "toy/input.hpp"

namespace {

toy::Canvas canvas;

void playUntilQuit(toy::Game& game) {
  SdlSession session(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
  DesktopWindow window;
  DesktopControls controls;
  DesktopBuzzer buzzer;
  FramePacer pacer;
  toy::Input input;

  while (!controls.quitRequested()) {
    controls.readFrame(input);
    game.update(input);
    game.draw(canvas);
    window.show(canvas);
    buzzer.setTone(game.toneHz());
    pacer.waitForNextFrame();
  }
}

}  // namespace

int main(int, char**) {
  try {
    toy::DemoGame game;
    playUntilQuit(game);
  } catch (const std::exception& error) {
    std::fprintf(stderr, "keychain_toy: %s\n", error.what());
    return 1;
  }
  return 0;
}
