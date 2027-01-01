# Keychain toy

A desktop stand-in for a keychain-size game console: a 280x240 screen, eight buttons, a scroll wheel and a one-note buzzer. The game code in `core/` knows nothing about the computer, so ESP32 firmware can reuse it unchanged.

## Setup

Needs a C++17 compiler, CMake 3.20 or newer, and SDL2. On a Mac:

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

Save one frame as an image without opening a window:

```bash
./build/desktop/keychain_toy --screenshot frame.bmp
```

## Controls

| Device | Computer |
| --- | --- |
| D-pad | Arrow keys |
| A / B | X / Z |
| Left / right shoulder | A / S |
| Scroll wheel up / down | Mouse wheel, or `]` / `[` for one click at a time |
| Quit | Escape or close the window |

The bracket keys help on a trackpad, which sends many scroll events per swipe.

## Hardware

The real device will be built on an ESP32-S3. The breadboard prototype will use an Arduino Nano ESP32 and a 1.69" ST7789 display.

Still to confirm once the parts arrive:

- **Screen orientation.** The code assumes the screen is mounted sideways, 280 wide by 240 tall, with the D-pad on its left and A/B on its right. If it is upright, swap the two numbers in `core/include/toy/device.hpp`.
- **Frame rate.** 30 frames per second is a starting target. The real limit has to be measured on the breadboard.

The next step is a `firmware/` ESP-IDF project that links the same `core/` and supplies the display, buttons, encoder and buzzer.
