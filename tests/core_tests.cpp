#include "canvas_tests.hpp"
#include "expect.hpp"
#include "input_tests.hpp"
#include "jingle_player_tests.hpp"

int main() {
  runCanvasTests();
  runInputTests();
  runJinglePlayerTests();
  return anyExpectationFailed() ? 1 : 0;
}
