cmake_minimum_required(VERSION 3.20)
project(fs-project LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(fs-project
  src/main.cpp
  src/app/App.cpp
  src/game/OverworldState.cpp
  src/game/Map.cpp
  src/game/TileSet.cpp
  src/game/MapBuilder.cpp
  src/game/Player.cpp
  src/game/Npc.cpp
  src/game/EventSystem.cpp
  src/game/EventAction.cpp
  src/game/FlagRegistry.cpp
  src/game/BattleState.cpp
  src/platform/SdlPlatform.cpp
  src/render/SdlRenderer2D.cpp
  src/ui/BitmapFont.cpp
  src/ui/DialogBox.cpp
  src/overlay/VirtualPadLayout.cpp
  src/overlay/VirtualPadOverlay.cpp
)

find_package(SDL3 REQUIRED CONFIG)
target_link_libraries(fs-project PRIVATE SDL3::SDL3)

target_include_directories(fs-project PRIVATE src)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)