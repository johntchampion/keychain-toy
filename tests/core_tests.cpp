#include <cstdio>

#include "toy/device.hpp"

namespace {

int failureCount = 0;

void expect(bool condition, const char* name) {
  std::printf("%s: %s\n", condition ? "pass" : "FAIL", name);
  if (!condition) {
    ++failureCount;
  }
}

void testScreenIsSideways() {
  expect(toy::kScreenWidth > toy::kScreenHeight, "screen is wider than it is tall");
}

}  // namespace

int main() {
  testScreenIsSideways();
  return failureCount == 0 ? 0 : 1;
}
