#pragma once
#include <SDL.h>

#include "sdl_error.hpp"

/// Keeps SDL initialized for as long as it exists.
class SdlSession {
 public:
  explicit SdlSession(Uint32 subsystems) { requireSdlSuccess(SDL_Init(subsystems)); }
  ~SdlSession() { SDL_Quit(); }
  SdlSession(const SdlSession&) = delete;
  SdlSession& operator=(const SdlSession&) = delete;
};
