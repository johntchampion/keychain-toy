#include <SDL.h>

#include <cstdio>
#include <cstring>
#include <exception>

#include "desktop_buzzer.hpp"
#include "desktop_controls.hpp"
#include "desktop_window.hpp"
#include "frame_pacer.hpp"
#include "screenshot.hpp"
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

void drawScreenshot(const toy::Game& game, const char* filePath) {
  game.draw(canvas);
  saveScreenshot(canvas, filePath);
}

bool isScreenshotRequest(int argumentCount, char** arguments) {
  return argumentCount == 3 && std::strcmp(arguments[1], "--screenshot") == 0;
}

int runCommand(int argumentCount, char** arguments) {
  toy::DemoGame game;
  if (argumentCount == 1) {
    playUntilQuit(game);
    return 0;
  }
  if (isScreenshotRequest(argumentCount, arguments)) {
    drawScreenshot(game, arguments[2]);
    return 0;
  }
  std::fprintf(stderr, "usage: keychain_toy [--screenshot <file.bmp>]\n");
  return 2;
}

}  // namespace

int main(int argumentCount, char** arguments) {
  try {
    return runCommand(argumentCount, arguments);
  } catch (const std::exception& error) {
    std::fprintf(stderr, "keychain_toy: %s\n", error.what());
    return 1;
  }
}
