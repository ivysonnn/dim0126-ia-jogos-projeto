cmake_minimum_required(VERSION 3.16)

project(dim0126-ia-jogos-projeto CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall ")

add_subdirectory(vendor/raylib)


add_library(ia-jogos INTERFACE)

target_include_directories(ia-jogos INTERFACE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(${CMAKE_PROJECT_NAME}
  src/main.cpp
  src/core/Game.cpp
  src/core/Character.cpp
  src/core/Player.cpp
  src/core/NPC.cpp
  src/core/TileMap.cpp
  src/path/AStar.cpp
)

target_link_libraries(${CMAKE_PROJECT_NAME}
  PRIVATE 
    ia-jogos
    raylib
)
