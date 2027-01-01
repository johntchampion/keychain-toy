#include "desktop_buzzer.hpp"

#include <stdexcept>

namespace {

constexpr int kSamplesPerSecond = 44100;
constexpr int kSamplesPerBuffer = 512;
constexpr Sint16 kQuietAmplitude = 1200;

}  // namespace

DesktopBuzzer::DesktopBuzzer() {
  SDL_AudioSpec spec{};
  spec.freq = kSamplesPerSecond;
  spec.format = AUDIO_S16SYS;
  spec.channels = 1;
  spec.samples = kSamplesPerBuffer;
  spec.callback = fillAudioBuffer;
  spec.userdata = this;

  device_ = SDL_OpenAudioDevice(nullptr, 0, &spec, nullptr, 0);
  if (device_ == 0) {
    throw std::runtime_error(SDL_GetError());
  }
  SDL_PauseAudioDevice(device_, 0);
}

DesktopBuzzer::~DesktopBuzzer() { SDL_CloseAudioDevice(device_); }

void DesktopBuzzer::fillAudioBuffer(void* buzzer, Uint8* buffer, int byteCount) {
  auto& self = *static_cast<DesktopBuzzer*>(buzzer);
  auto* samples = reinterpret_cast<Sint16*>(buffer);
  const int sampleCount = byteCount / static_cast<int>(sizeof(Sint16));
  const int frequencyHz = self.frequencyHz_;

  for (int i = 0; i < sampleCount; ++i) {
    samples[i] = self.nextSample(frequencyHz);
  }
}

Sint16 DesktopBuzzer::nextSample(int frequencyHz) {
  if (frequencyHz == 0) {
    return 0;
  }
  wavePosition_ += static_cast<double>(frequencyHz) / kSamplesPerSecond;
  if (wavePosition_ >= 1.0) {
    wavePosition_ -= 1.0;
  }
  return wavePosition_ < 0.5 ? kQuietAmplitude : -kQuietAmplitude;
}
