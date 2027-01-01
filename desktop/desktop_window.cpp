#include "desktop_window.hpp"

#include "sdl_error.hpp"
#include "toy/device.hpp"

namespace {

constexpr int kWindowScale = 3;
constexpr int kBytesPerRow = toy::kScreenWidth * static_cast<int>(sizeof(toy::Color));

}  // namespace

DesktopWindow::DesktopWindow() {
  window_ = requireSdl(SDL_CreateWindow("Keychain Toy", SDL_WINDOWPOS_CENTERED,
                                        SDL_WINDOWPOS_CENTERED, toy::kScreenWidth * kWindowScale,
                                        toy::kScreenHeight * kWindowScale,
                                        SDL_WINDOW_ALLOW_HIGHDPI));
  renderer_ = requireSdl(SDL_CreateRenderer(window_, -1, 0));
  texture_ = requireSdl(SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_RGB565,
                                          SDL_TEXTUREACCESS_STREAMING, toy::kScreenWidth,
                                          toy::kScreenHeight));
  requireSdlSuccess(SDL_SetTextureScaleMode(texture_, SDL_ScaleModeNearest));
}

DesktopWindow::~DesktopWindow() {
  SDL_DestroyTexture(texture_);
  SDL_DestroyRenderer(renderer_);
  SDL_DestroyWindow(window_);
}

void DesktopWindow::show(const toy::Canvas& canvas) {
  requireSdlSuccess(SDL_UpdateTexture(texture_, nullptr, canvas.pixels(), kBytesPerRow));
  requireSdlSuccess(SDL_RenderCopy(renderer_, texture_, nullptr, nullptr));
  SDL_RenderPresent(renderer_);
}
