#pragma once
#include <chrono>

/// Holds the loop to the toy's frame rate, dropping lost time instead of catching up.
class FramePacer {
 public:
  void waitForNextFrame();

 private:
  using Clock = std::chrono::steady_clock;

  Clock::time_point nextFrameTime_ = Clock::now();
};
