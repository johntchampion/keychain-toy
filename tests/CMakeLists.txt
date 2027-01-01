add_executable(core_tests
  core_tests.cpp
  canvas_tests.cpp
  demo_game_tests.cpp
  expect.cpp
  input_tests.cpp
  jingle_player_tests.cpp
)
target_link_libraries(core_tests PRIVATE toy_core)
add_test(NAME core_tests COMMAND core_tests)
