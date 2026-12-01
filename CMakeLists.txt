cmake_minimum_required(VERSION 4.5)
project(chess_engine CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(engine
  src/main.cc
  src/board.cc
)

target_compile_options(engine PRIVATE -Wall -Wextra -Wpedantic -Wshadow)

target_compile_options(engine PRIVATE $<$<CONFIG:Debug>:-fsanitize=address,undefined>)
target_link_options(engine PRIVATE $<$<CONFIG:Debug>:-fsanitize=address,undefined>)
