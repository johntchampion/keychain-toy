#include "canvas_tests.hpp"
#include "demo_game_tests.hpp"
#include "expect.hpp"
#include "input_tests.hpp"
#include "jingle_player_tests.hpp"

int main() {
  runCanvasTests();
  runInputTests();
  runJinglePlayerTests();
  runDemoGameTests();
  return anyExpectationFailed() ? 1 : 0;
}
