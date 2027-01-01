#pragma once
#include <SDL.h>

/// The window that stands in for the toy's display.
class DesktopWindow {
 public:
  DesktopWindow();
  ~DesktopWindow();
  DesktopWindow(const DesktopWindow&) = delete;
  DesktopWindow& operator=(const DesktopWindow&) = delete;

  void showBlank();

 private:
  SDL_Window* window_ = nullptr;
  SDL_Renderer* renderer_ = nullptr;
};
