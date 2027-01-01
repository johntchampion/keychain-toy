find_package(SDL2 REQUIRED CONFIG)

add_executable(keychain_toy
  main.cpp
  desktop_buzzer.cpp
  desktop_controls.cpp
  desktop_window.cpp
  frame_pacer.cpp
  screenshot.cpp
)
target_link_libraries(keychain_toy PRIVATE toy_core SDL2::SDL2)
