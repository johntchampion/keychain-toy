# Keychain toy

`core/` holds all game code, `desktop/` runs it with SDL2, and `tests/` checks the core. See `README.md` for the controls and the target hardware.

## Commands

```bash
cmake -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/desktop/keychain_toy
./build/desktop/keychain_toy --screenshot frame.bmp   # no window
```

## Rules for core code

These keep the code able to run on the chip.

- Never include SDL, ESP-IDF or operating system headers in `core/`.
- Count time in frames. Never read a clock.
- Allocate no memory while a game is running. The chip has 512 KB of internal memory and one frame uses 134,400 bytes of it.
- Make the single `Canvas` static.
- Store sprites and jingles as `constexpr` data, so they can stay in flash.
- Clip all drawing at the screen edges.
- Use names that explain themselves. Comment only on workarounds or anything surprising, and keep doc comments to a line.
- Give each function one job, and split files before they grow unwieldy.

## Rules for desktop code and tests

- SDL2 is the only library. Don't add others, including test frameworks and image loaders, without asking.
- Run the loop at a fixed `kFramesPerSecond`. If the computer falls behind, drop the lost time instead of running extra updates.
- Tests are one plain program that uses `expect(condition, name)`. Avoid `assert`, which release builds remove.

## When adding firmware

- Put it in `firmware/` as an ESP-IDF project that links `core/` unchanged and runs the same loop as `desktop/main.cpp`.
- The ST7789 expects the two bytes of each color in the opposite order from the chip's memory. Swap them in the firmware's display code, not in `Canvas`.
- Keep pin numbers in one settings file, because the breadboard and the custom board use different pins.
- `core/` builds with `-fno-exceptions -fno-rtti` to match ESP-IDF's defaults.
