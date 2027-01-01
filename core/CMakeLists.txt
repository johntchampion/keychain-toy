add_library(toy_core STATIC
  src/canvas.cpp
  src/demo_game.cpp
  src/input.cpp
  src/jingle_player.cpp
)
target_include_directories(toy_core PUBLIC include)
target_compile_options(toy_core PRIVATE -fno-exceptions -fno-rtti)
