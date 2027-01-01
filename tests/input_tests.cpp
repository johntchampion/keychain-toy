#include "input_tests.hpp"

#include "expect.hpp"
#include "toy/input.hpp"

namespace {

using toy::Button;

constexpr toy::ButtonStates kNothingHeld{};

toy::ButtonStates holding(Button button) {
  toy::ButtonStates states{};
  states[static_cast<std::size_t>(button)] = true;
  return states;
}

void testHoldingCountsAsOnePress() {
  constexpr int kFramesHeld = 10;
  toy::Input input;
  int pressCount = 0;
  int heldCount = 0;
  for (int frame = 0; frame < kFramesHeld; ++frame) {
    input.beginFrame(holding(Button::A), 0);
    pressCount += input.wasPressed(Button::A) ? 1 : 0;
    heldCount += input.isHeld(Button::A) ? 1 : 0;
  }
  expect(pressCount == 1, "holding a button counts as one press");
  expect(heldCount == kFramesHeld, "a held button reads as held on every frame");
}

void testPressingAgainAfterRelease() {
  toy::Input input;
  input.beginFrame(holding(Button::A), 0);
  input.beginFrame(kNothingHeld, 0);
  expect(!input.isHeld(Button::A) && !input.wasPressed(Button::A),
         "a released button is neither held nor pressed");
  input.beginFrame(holding(Button::A), 0);
  expect(input.wasPressed(Button::A), "pressing again after a release counts as a new press");
}

void testButtonsAreIndependent() {
  toy::Input input;
  input.beginFrame(holding(Button::Left), 0);
  expect(!input.isHeld(Button::Right) && !input.wasPressed(Button::Right),
         "pressing one button leaves the others alone");
  input.beginFrame(holding(Button::Right), 0);
  expect(input.wasPressed(Button::Right) && !input.isHeld(Button::Left),
         "switching buttons presses the new one and releases the old one");
}

void testWheelClicksLastOneFrame() {
  toy::Input input;
  input.beginFrame(kNothingHeld, -3);
  expect(input.wheelClicks() == -3, "wheel clicks keep their direction and count");
  input.beginFrame(kNothingHeld, 0);
  expect(input.wheelClicks() == 0, "wheel clicks do not carry over to the next frame");
}

}  // namespace

void runInputTests() {
  testHoldingCountsAsOnePress();
  testPressingAgainAfterRelease();
  testButtonsAreIndependent();
  testWheelClicksLastOneFrame();
}
