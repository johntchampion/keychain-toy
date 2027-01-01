#include "canvas_tests.hpp"
#include "expect.hpp"

int main() {
  runCanvasTests();
  return anyExpectationFailed() ? 1 : 0;
}
