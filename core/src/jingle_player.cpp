#include "toy/jingle_player.hpp"

namespace toy {

void JinglePlayer::start(const Note* notes, std::size_t length) {
  notes_ = notes;
  notesLeft_ = length;
  framesLeft_ = notes->frames;
}

void JinglePlayer::advanceFrame() {
  if (notesLeft_ == 0 || --framesLeft_ > 0) {
    return;
  }
  ++notes_;
  --notesLeft_;
  if (notesLeft_ > 0) {
    framesLeft_ = notes_->frames;
  }
}

int JinglePlayer::frequencyHz() const { return notesLeft_ > 0 ? notes_->frequencyHz : 0; }

}  // namespace toy
