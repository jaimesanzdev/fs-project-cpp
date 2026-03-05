cmake_minimum_required(VERSION 3.20)
project(fs-project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(fs-project
  src/main.cpp
  src/app/App.cpp
  src/platform/SdlPlatform.cpp
  src/render/SdlRenderer2D.cpp
  src/overlay/VirtualPadLayout.cpp
  src/overlay/VirtualPadOverlay.cpp
)

find_package(SDL3 REQUIRED CONFIG)
target_link_libraries(fs-project PRIVATE SDL3::SDL3)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)