#include "expect.hpp"

#include <cstdio>

namespace {

bool anyFailed = false;

}  // namespace

void expect(bool condition, const char* name) {
  std::printf("%s: %s\n", condition ? "pass" : "FAIL", name);
  if (!condition) {
    anyFailed = true;
  }
}

bool anyExpectationFailed() { return anyFailed; }
