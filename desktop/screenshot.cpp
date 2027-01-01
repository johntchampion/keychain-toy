#include "screenshot.hpp"

#include <SDL.h>

#include <memory>

#include "sdl_error.hpp"
#include "toy/device.hpp"

namespace {

constexpr int kBitsPerPixel = 16;
constexpr int kBytesPerRow = toy::kScreenWidth * static_cast<int>(sizeof(toy::Color));

using SurfacePointer = std::unique_ptr<SDL_Surface, decltype(&SDL_FreeSurface)>;

SurfacePointer wrapInSurface(const toy::Canvas& canvas) {
  // SDL takes a mutable pointer even for surfaces that are only read.
  auto* pixels = const_cast<toy::Color*>(canvas.pixels());
  return {requireSdl(SDL_CreateRGBSurfaceWithFormatFrom(pixels, toy::kScreenWidth,
                                                        toy::kScreenHeight, kBitsPerPixel,
                                                        kBytesPerRow, SDL_PIXELFORMAT_RGB565)),
          SDL_FreeSurface};
}

}  // namespace

void saveScreenshot(const toy::Canvas& canvas, const char* filePath) {
  const SurfacePointer surface = wrapInSurface(canvas);
  requireSdlSuccess(SDL_SaveBMP(surface.get(), filePath));
}
