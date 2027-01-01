#include "canvas_tests.hpp"
#include "expect.hpp"
#include "input_tests.hpp"

int main() {
  runCanvasTests();
  runInputTests();
  return anyExpectationFailed() ? 1 : 0;
}
