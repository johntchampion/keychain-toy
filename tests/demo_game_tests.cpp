#include "demo_game_tests.hpp"

#include "expect.hpp"
#include "toy/demo_game.hpp"

namespace {

using toy::Button;
using toy::DemoGame;

constexpr int kFramesToCrossScreen = toy::kScreenWidth;
constexpr int kFarRight = toy::kScreenWidth - DemoGame::kSpriteSize;
constexpr int kFarBottom = toy::kScreenHeight - DemoGame::kSpriteSize;

toy::Canvas canvas;

/// A demo game with someone at the controls.
class PlayedDemo {
 public:
  void hold(Button button, int frames) {
    toy::ButtonStates states{};
    states[static_cast<std::size_t>(button)] = true;
    for (int frame = 0; frame < frames; ++frame) {
      playFrame(states, 0);
    }
  }

  void tap(Button button) {
    hold(button, 1);
    playFrame({}, 0);
  }

  void scroll(int wheelClicks) { playFrame({}, wheelClicks); }

  toy::Color backgroundColor() const {
    game_.draw(canvas);
    return canvas.pixelAt(0, 0);
  }

  const DemoGame& game() const { return game_; }

 private:
  void playFrame(const toy::ButtonStates& heldNow, int wheelClicks) {
    input_.beginFrame(heldNow, wheelClicks);
    game_.update(input_);
  }

  DemoGame game_;
  toy::Input input_;
};

bool isCentered(const DemoGame& game) {
  return game.spriteX() == DemoGame::kCenteredX && game.spriteY() == DemoGame::kCenteredY;
}

void testSpriteStopsAtEveryEdge() {
  PlayedDemo demo;
  demo.hold(Button::Left, kFramesToCrossScreen);
  expect(demo.game().spriteX() == 0, "sprite stops at the left edge");
  demo.hold(Button::Right, kFramesToCrossScreen);
  expect(demo.game().spriteX() == kFarRight, "sprite stops at the right edge");
  demo.hold(Button::Up, kFramesToCrossScreen);
  expect(demo.game().spriteY() == 0, "sprite stops at the top edge");
  demo.hold(Button::Down, kFramesToCrossScreen);
  expect(demo.game().spriteY() == kFarBottom, "sprite stops at the bottom edge");
}

void testWheelChangesSpeedWithinLimits() {
  PlayedDemo demo;
  const int startingSpeed = demo.game().speed();
  demo.scroll(1);
  expect(demo.game().speed() == startingSpeed + 1, "scrolling up one click speeds up by one");
  demo.scroll(100);
  expect(demo.game().speed() == 10, "speed stops at 10");
  demo.scroll(-100);
  expect(demo.game().speed() == 1, "speed stops at 1");
}

void testSpriteMovesBySpeed() {
  PlayedDemo demo;
  demo.scroll(DemoGame::kMaxSpeed);
  demo.hold(Button::Right, 1);
  expect(demo.game().spriteX() == DemoGame::kCenteredX + DemoGame::kMaxSpeed,
         "sprite moves by its speed each frame");
}

void testBRecentersSprite() {
  PlayedDemo demo;
  demo.hold(Button::Left, 5);
  demo.hold(Button::Up, 5);
  expect(!isCentered(demo.game()), "D-pad moves the sprite off center");
  demo.tap(Button::B);
  expect(isCentered(demo.game()), "B sends the sprite back to the center");
}

void testAPlaysJingleThatEnds() {
  constexpr int kLongerThanTheJingle = 60;
  PlayedDemo demo;
  expect(demo.game().toneHz() == 0, "demo starts silent");
  demo.hold(Button::A, 1);
  expect(demo.game().toneHz() > 0, "A starts the jingle on the same frame");
  demo.hold(Button::A, kLongerThanTheJingle);
  expect(demo.game().toneHz() == 0, "the jingle ends and does not repeat while A is held");
}

void testShouldersStepThroughBackgrounds() {
  PlayedDemo demo;
  const toy::Color startingColor = demo.backgroundColor();
  demo.tap(Button::RightShoulder);
  expect(demo.backgroundColor() != startingColor, "right shoulder changes the background");
  demo.tap(Button::LeftShoulder);
  expect(demo.backgroundColor() == startingColor, "left shoulder steps back");
  demo.tap(Button::LeftShoulder);
  expect(demo.backgroundColor() != startingColor, "left shoulder wraps past the first color");
  demo.tap(Button::RightShoulder);
  expect(demo.backgroundColor() == startingColor, "right shoulder wraps past the last color");
}

}  // namespace

void runDemoGameTests() {
  testSpriteStopsAtEveryEdge();
  testWheelChangesSpeedWithinLimits();
  testSpriteMovesBySpeed();
  testBRecentersSprite();
  testAPlaysJingleThatEnds();
  testShouldersStepThroughBackgrounds();
}
