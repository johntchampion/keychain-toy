#include "jingle_player_tests.hpp"

#include "expect.hpp"
#include "toy/jingle_player.hpp"

namespace {

constexpr toy::Note kJingleWithRest[] = {{440, 2}, {0, 3}, {880, 1}};

bool soundsFor(toy::JinglePlayer& player, int frequencyHz, int frames) {
  for (int frame = 0; frame < frames; ++frame) {
    if (player.frequencyHz() != frequencyHz) {
      return false;
    }
    player.advanceFrame();
  }
  return true;
}

void testSilentBeforePlaying() {
  toy::JinglePlayer player;
  player.advanceFrame();
  expect(player.frequencyHz() == 0, "player is silent before any jingle");
}

void testPlaysNotesInOrderThenStops() {
  constexpr int kFramesPastTheEnd = 5;
  toy::JinglePlayer player;
  player.play(kJingleWithRest);
  expect(soundsFor(player, 440, 2), "first note lasts its full length");
  expect(soundsFor(player, 0, 3), "a rest is silent for its full length");
  expect(soundsFor(player, 880, 1), "the note after a rest plays");
  expect(soundsFor(player, 0, kFramesPastTheEnd), "player stays silent at the end");
}

void testPlayingAgainRestarts() {
  toy::JinglePlayer player;
  player.play(kJingleWithRest);
  player.advanceFrame();
  player.play(kJingleWithRest);
  expect(soundsFor(player, 440, 2) && player.frequencyHz() == 0,
         "playing again restarts from the first note");
}

}  // namespace

void runJinglePlayerTests() {
  testSilentBeforePlaying();
  testPlaysNotesInOrderThenStops();
  testPlayingAgainRestarts();
}
