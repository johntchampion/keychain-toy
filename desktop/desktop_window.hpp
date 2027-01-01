#pragma once
#include <SDL.h>

#include "toy/canvas.hpp"

/// The window that stands in for the toy's display.
class DesktopWindow {
 public:
  DesktopWindow();
  ~DesktopWindow();
  DesktopWindow(const DesktopWindow&) = delete;
  DesktopWindow& operator=(const DesktopWindow&) = delete;

  void show(const toy::Canvas& canvas);

 private:
  SDL_Window* window_ = nullptr;
  SDL_Renderer* renderer_ = nullptr;
  SDL_Texture* texture_ = nullptr;
};
