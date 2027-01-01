#pragma once
#include <cstddef>

namespace toy {

/// frequencyHz of 0 is a rest.
struct Note {
  int frequencyHz;
  int frames;
};

/// Plays one note at a time, as the buzzer does.
class JinglePlayer {
 public:
  template <std::size_t Length>
  void play(const Note (&notes)[Length]) { start(notes, Length); }

  void advanceFrame();

  /// The tone to sound now, or 0 for silence.
  int frequencyHz() const;

 private:
  void start(const Note* notes, std::size_t length);

  const Note* notes_ = nullptr;
  std::size_t notesLeft_ = 0;
  int framesLeft_ = 0;
};

}  // namespace toy
