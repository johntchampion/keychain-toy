#pragma once
#include <SDL.h>

#include <atomic>

/// Stands in for the toy's buzzer with a quiet square wave.
class DesktopBuzzer {
 public:
  DesktopBuzzer();
  ~DesktopBuzzer();
  DesktopBuzzer(const DesktopBuzzer&) = delete;
  DesktopBuzzer& operator=(const DesktopBuzzer&) = delete;

  /// Sounds this tone until the next call. 0 is silence.
  void setTone(int frequencyHz) { frequencyHz_ = frequencyHz; }

 private:
  static void fillAudioBuffer(void* buzzer, Uint8* buffer, int byteCount);
  Sint16 nextSample(int frequencyHz);

  std::atomic<int> frequencyHz_{0};
  double wavePosition_ = 0.0;
  SDL_AudioDeviceID device_ = 0;
};
