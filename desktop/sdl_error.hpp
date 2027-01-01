#pragma once
#include <SDL.h>

#include <stdexcept>

/// Returns the resource, or throws SDL's error message if it is null.
template <typename Resource>
Resource* requireSdl(Resource* resource) {
  if (resource == nullptr) {
    throw std::runtime_error(SDL_GetError());
  }
  return resource;
}

/// Throws SDL's error message if the status code reports a failure.
inline void requireSdlSuccess(int status) {
  if (status < 0) {
    throw std::runtime_error(SDL_GetError());
  }
}
