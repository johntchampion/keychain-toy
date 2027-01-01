#include "desktop_window.hpp"

#include "sdl_error.hpp"
#include "toy/device.hpp"

namespace {

constexpr int kWindowScale = 3;

}  // namespace

DesktopWindow::DesktopWindow() {
  window_ = requireSdl(SDL_CreateWindow("Keychain Toy", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, toy::kScreenWidth * kWindowScale,
                                        toy::kScreenHeight * kWindowScale,
                                        SDL_WINDOW_ALLOW_HIGHDPI));
  renderer_ = requireSdl(SDL_CreateRenderer(window_, -1, 0));
}

DesktopWindow::~DesktopWindow() {
  SDL_DestroyRenderer(renderer_);
  SDL_DestroyWindow(window_);
}

void DesktopWindow::showBlank() {
  SDL_RenderClear(renderer_);
  SDL_RenderPresent(renderer_);
}
