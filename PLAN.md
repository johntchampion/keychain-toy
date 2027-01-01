# Keychain toy: desktop bootstrap plan

Jan 1, 2027 · @John Champion

Build a desktop program that stands in for the keychain toy: a 280x240 screen in a window, eight buttons on the keyboard, a scroll wheel and a one-note buzzer. All game code goes in a library that knows nothing about the computer, so ESP32 firmware can reuse it unchanged once the parts arrive.

## Scope

The real device is a keychain-size game console built on an ESP32-S3. The breadboard prototype will use an Arduino Nano ESP32 and a 1.69" ST7789 display.

**Build now**

- A core library with the screen, input, sprites, jingles and one demo
- A desktop app that runs it
- A small test program for the core

**Leave out for now**

- ESP-IDF, firmware and an empty `firmware/` folder
- Menus, saved data, text rendering and a second game
- Any library besides SDL2, including test frameworks and image loaders
- Wireless features

## Setup

The project needs a C++17 compiler, CMake 3.20 or newer, and SDL2. On a Mac:

```bash
xcode-select --install   # skip if already installed
brew install cmake sdl2
```

Build, test and run from the project root:

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/desktop/keychain_toy
```

## Project structure

```text
keychain-toy/
  CMakeLists.txt
  CLAUDE.md
  README.md
  .gitignore            # build/
  core/                 # no SDL, no ESP-IDF, no operating system calls
    CMakeLists.txt
    include/toy/
      device.hpp        # screen size and frame rate
      input.hpp
      canvas.hpp
      jingle_player.hpp
      game.hpp
      demo_game.hpp
    src/
  desktop/              # the only place SDL appears
    CMakeLists.txt
    main.cpp            # short: set up, run the loop, shut down
    desktop_window.*    # shows the canvas
    desktop_controls.*  # keyboard and mouse wheel to Input
    desktop_buzzer.*    # square wave
  tests/
    CMakeLists.txt
    core_tests.cpp
```

Root `CMakeLists.txt`:

```cmake
cmake_minimum_required(VERSION 3.20)
project(keychain_toy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()
add_compile_options(-Wall -Wextra -Werror)

enable_testing()
add_subdirectory(core)
add_subdirectory(desktop)
add_subdirectory(tests)
```

In `core/CMakeLists.txt`, build a static library named `toy_core` with `-fno-exceptions -fno-rtti`, matching ESP-IDF’s defaults. In `desktop/CMakeLists.txt`, use `find_package(SDL2 REQUIRED CONFIG)` and link `SDL2::SDL2`.

## Core interface

Each frame, the desktop app reads the controls, calls `update`, calls `draw`, shows the pixels and sets the tone. The firmware will later run the same loop with real hardware. Use these headers as written.

`device.hpp`

```cpp
#pragma once

namespace toy {

constexpr int kScreenWidth = 280;
constexpr int kScreenHeight = 240;
constexpr int kFramesPerSecond = 30;

}  // namespace toy
```

`input.hpp`

```cpp
#pragma once
#include <array>
#include <cstddef>

namespace toy {

enum class Button { Up, Down, Left, Right, A, B, LeftShoulder, RightShoulder, Count };

constexpr std::size_t kButtonCount = static_cast<std::size_t>(Button::Count);
using ButtonStates = std::array<bool, kButtonCount>;

/// Everything the player did during one frame.
class Input {
 public:
  /// Call once per frame. Positive wheelClicks means scrolled up.
  void beginFrame(const ButtonStates& heldNow, int wheelClicks);

  bool isHeld(Button button) const;
  bool wasPressed(Button button) const;
  int wheelClicks() const { return wheelClicks_; }

 private:
  ButtonStates held_{};
  ButtonStates heldLastFrame_{};
  int wheelClicks_ = 0;
};

}  // namespace toy
```

`canvas.hpp`

```cpp
#pragma once
#include <array>
#include <cstdint>

#include "toy/device.hpp"

namespace toy {

using Color = std::uint16_t;

/// Packs 8-bit channels into RGB565, the display's native format.
constexpr Color rgb(int red, int green, int blue) {
  return static_cast<Color>(((red & 0xF8) << 8) | ((green & 0xFC) << 3) | (blue >> 3));
}

struct Sprite {
  int width;
  int height;
  const Color* pixels;
  Color transparent;
};

/// One full frame. Uses 134,400 bytes, so never put it on the stack.
class Canvas {
 public:
  void clear(Color color);
  void fillRect(int x, int y, int width, int height, Color color);
  void drawSprite(const Sprite& sprite, int x, int y);

  Color pixelAt(int x, int y) const;
  const Color* pixels() const { return pixels_.data(); }

 private:
  void setPixel(int x, int y, Color color);

  std::array<Color, kScreenWidth * kScreenHeight> pixels_{};
};

}  // namespace toy
```

`jingle_player.hpp`

```cpp
#pragma once
#include <cstddef>

namespace toy {

/// frequencyHz of 0 is a rest.
struct Note {
  int frequencyHz;
  int frames;
};

/// Plays one note at a time, as the buzzer does.
class JinglePlayer {
 public:
  template <std::size_t Length>
  void play(const Note (&notes)[Length]) { start(notes, Length); }

  void advanceFrame();

  /// The tone to sound now, or 0 for silence.
  int frequencyHz() const;

 private:
  void start(const Note* notes, std::size_t length);

  const Note* notes_ = nullptr;
  std::size_t notesLeft_ = 0;
  int framesLeft_ = 0;
};

}  // namespace toy
```

`game.hpp`

```cpp
#pragma once
#include "toy/canvas.hpp"
#include "toy/input.hpp"

namespace toy {

class Game {
 public:
  virtual ~Game() = default;

  /// Advances the game by exactly one frame.
  virtual void update(const Input& input) = 0;
  virtual void draw(Canvas& canvas) const = 0;

  /// The tone the buzzer should sound now, or 0 for silence.
  virtual int toneHz() const = 0;
};

}  // namespace toy
```

## Rules for core code

Copy these into `CLAUDE.md`, along with the build commands. They keep the code able to run on the chip.

- Never include SDL, ESP-IDF or operating system headers in `core/`.
- Count time in frames. Never read a clock.
- Allocate no memory while a game is running. The chip has 512 KB of internal memory and one frame uses 134,400 bytes of it.
- Make the single `Canvas` static.
- Store sprites and jingles as `constexpr` data, so they can stay in flash.
- Clip all drawing at the screen edges.
- Use names that explain themselves. Comment only on workarounds or anything surprising, and keep doc comments to a line.
- Give each function one job, and split files before they grow unwieldy.

## Controls

| Device | Computer |
| --- | --- |
| D-pad | Arrow keys |
| A / B | X / Z |
| Left / right shoulder | A / S |
| Scroll wheel up / down | Mouse wheel, or \] / \[ for one click at a time |
| Quit | Escape or close the window |

The bracket keys matter on a trackpad, which sends many scroll events per swipe.

## Build steps

Finish and check each step before starting the next. Commit after each one.

1. **Project skeleton.** Create the CMake files, `.gitignore`, `README.md` and `CLAUDE.md`, with a window that opens and closes.
   - Check: the build has no warnings, and Escape quits.
2. **Screen.** Write `Canvas` and show it in the window at 3x scale with sharp pixels. Use an `SDL_PIXELFORMAT_RGB565` texture.
   - Check: tests cover clipping at every edge and transparent sprite pixels.
3. **Controls.** Write `Input` and the keyboard and wheel mapping. Count key presses that start and end within one frame.
   - Check: tests show that holding a button counts as one press.
4. **Sound.** Write `JinglePlayer`, then a quiet square wave in the SDL audio callback. Share the frequency through a `std::atomic<int>`.
   - Check: tests cover note order, rests and silence at the end.
5. **Demo.** Write `DemoGame` to exercise every input:
   - The D-pad moves a 16x16 sprite, which stops at the screen edges.
   - The wheel changes its speed from 1 to 10 pixels per frame.
   - A plays a short jingle, and B sends the sprite back to the center.
   - The shoulder buttons step through background colors.
   - Check: tests cover the edges and the speed limits.
6. **Screenshot option.** Make `--screenshot <file.bmp>` draw one frame, save it with `SDL_SaveBMP` and exit without opening a window.
   - Check: the saved image is 280x240 and shows the sprite.

Run the loop at a fixed 30 frames per second. If the computer falls behind, drop the lost time instead of running extra updates.

For tests, write one plain program with a small `expect(condition, name)` helper that returns a nonzero exit code on failure. Avoid `assert`, which release builds remove.

## Done when

- [ ] A fresh clone builds and runs with the commands under Setup
- [ ] All tests pass and the build has no warnings
- [ ] Every control in the table does something visible or audible in the demo
- [ ] Searching `core/` for `SDL` finds nothing

## Assumptions to confirm

- **The screen is mounted sideways**, 280 wide by 240 tall, with the D-pad on its left and A/B on its right. If it is upright, swap the two numbers in `device.hpp`.
- **30 frames per second is a starting target.** The real limit has to be measured on the breadboard.

## When the parts arrive

Add a `firmware/` ESP-IDF project that links the same `core/` and supplies the display, buttons, encoder and buzzer. Two details will matter then:

- The ST7789 expects the two bytes of each color in the opposite order from the chip’s memory. Swap them in the firmware’s display code, not in `Canvas`.
- Keep pin numbers in one settings file, because the breadboard and the custom board use different pins.
