#include "frame_pacer.hpp"

#include <algorithm>
#include <thread>

#include "toy/device.hpp"

namespace {

constexpr std::chrono::nanoseconds kFrameDuration =
    std::chrono::nanoseconds(std::chrono::seconds(1)) / toy::kFramesPerSecond;

}  // namespace

void FramePacer::waitForNextFrame() {
  nextFrameTime_ = std::max(nextFrameTime_ + kFrameDuration, Clock::now());
  std::this_thread::sleep_until(nextFrameTime_);
}
